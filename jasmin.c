#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "jasmin.h"

/* ================== Phân loại kiểu theo "lớp" JVM ================== */
/* 'I' = int-like (int, bool, char), 'F' = float, 'D' = double, 'A' = String */
static char cls(int t) {
    switch (t) {
    case T_FLOAT:  return 'F';
    case T_DOUBLE: return 'D';
    case T_STRING: return 'A';
    default:       return 'I';
    }
}
static int slots(int t) { return cls(t) == 'D' ? 2 : 1; }

static const char *desc_println(int t) {
    switch (t) {
    case T_BOOL:   return "Z";
    case T_CHAR:   return "C";
    case T_FLOAT:  return "F";
    case T_DOUBLE: return "D";
    case T_STRING: return "Ljava/lang/String;";
    default:       return "I";
    }
}

/* ================== Bảng biến cục bộ (tên TAC -> chỉ số local JVM) ================== */
typedef struct { char *name; int type; int index; } Local;
static Local *locals = NULL;
static int n_locals = 0, next_index = 1;      /* local 0 dành cho String[] args */

static int find_local(const char *name) {
    for (int i = 0; i < n_locals; i++)
        if (strcmp(locals[i].name, name) == 0) return i;
    return -1;
}

static void build_locals(void) {
    int n = 0;
    for (const TacVarInfo *p = tac_get_var_table(); p; p = p->next) n++;
    locals = calloc(n ? n : 1, sizeof(Local));
    n_locals = 0; next_index = 1;
    /* bảng tạo theo kiểu chèn đầu -> duyệt ngược để chỉ số tăng theo thứ tự khai báo */
    for (int k = n - 1; k >= 0; k--) {
        const TacVarInfo *p = tac_get_var_table();
        for (int i = 0; i < k; i++) p = p->next;
        locals[n_locals].name = (char *)p->name;
        locals[n_locals].type = p->type;
        locals[n_locals].index = next_index;
        next_index += slots(p->type);
        n_locals++;
    }
}

/* ================== Hằng (literal) ================== */
/* Suy kiểu của toán hạng: biến/tạm -> tra bảng; hằng -> dựa vào dạng chữ */
static int operand_type(const char *s) {
    int i = find_local(s);
    if (i >= 0) return locals[i].type;
    if (!strcmp(s, "true") || !strcmp(s, "false")) return T_BOOL;
    if (s[0] == '\'') return T_CHAR;
    if (s[0] == '"')  return T_STRING;
    size_t len = strlen(s);
    if (len && (s[len-1] == 'f' || s[len-1] == 'F')) return T_FLOAT;
    if (strpbrk(s, ".eE")) return T_DOUBLE;
    return T_INT;
}

static FILE *o;

static void emit_int(int v) {
    if (v >= -1 && v <= 5)            fprintf(o, v == -1 ? "    iconst_m1\n" : "    iconst_%d\n", v);
    else if (v >= -128 && v <= 127)   fprintf(o, "    bipush %d\n", v);
    else if (v >= -32768 && v <= 32767) fprintf(o, "    sipush %d\n", v);
    else                              fprintf(o, "    ldc %d\n", v);
}

static int char_code(const char *lit) {   /* lit có dạng 'a' hoặc '\n' */
    if (lit[1] != '\\') return (unsigned char)lit[1];
    switch (lit[2]) {
    case 'n': return 10; case 't': return 9;  case 'r': return 13;
    case '0': return 0;  case 'b': return 8;  case 'f': return 12;
    default:  return (unsigned char)lit[2];   /* \' \\ \" ... */
    }
}

/* Chuỗi UPL (có dấu " và escape) -> chuỗi Jasmin an toàn (UTF-8 -> \uXXXX) */
static void emit_string_literal(const char *lit) {
    size_t n = strlen(lit);
    fputc('"', o);
    for (size_t i = 1; i + 1 < n; ) {
        unsigned cp; unsigned char c = (unsigned char)lit[i];
        if (c == '\\' && i + 2 < n + 0) {
            char e = lit[i+1]; i += 2;
            switch (e) {
            case 'n': cp = 10; break; case 't': cp = 9; break; case 'r': cp = 13; break;
            case '0': cp = 0;  break; case 'b': cp = 8; break; case 'f': cp = 12; break;
            default:  cp = (unsigned char)e;
            }
        } else if (c < 0x80) { cp = c; i++; }
        else if ((c & 0xE0) == 0xC0 && i + 1 < n) { cp = ((c & 0x1F) << 6) | (lit[i+1] & 0x3F); i += 2; }
        else if ((c & 0xF0) == 0xE0 && i + 2 < n) { cp = ((c & 0x0F) << 12) | ((lit[i+1] & 0x3F) << 6) | (lit[i+2] & 0x3F); i += 3; }
        else if ((c & 0xF8) == 0xF0 && i + 3 < n) {
            cp = ((c & 0x07) << 18) | ((lit[i+1] & 0x3F) << 12) | ((lit[i+2] & 0x3F) << 6) | (lit[i+3] & 0x3F); i += 4;
        } else { cp = c; i++; }

        if (cp == '"')       fputs("\\\"", o);
        else if (cp == '\\') fputs("\\\\", o);
        else if (cp == '\n') fputs("\\n", o);
        else if (cp == '\t') fputs("\\t", o);
        else if (cp == '\r') fputs("\\r", o);
        else if (cp >= 32 && cp < 127) fputc((int)cp, o);
        else if (cp >= 0x10000) {
            cp -= 0x10000;
            fprintf(o, "\\u%04x\\u%04x", 0xD800 + (cp >> 10), 0xDC00 + (cp & 0x3FF));
        } else fprintf(o, "\\u%04x", cp);
    }
    fputc('"', o);
}

/* In số thực dạng Jasmin hiểu được (luôn có dấu '.'; bỏ hậu tố f/F) */
static void emit_real_literal(const char *s, int is_float) {
    char *buf = strdup(s);
    size_t len = strlen(buf);
    if (len && (buf[len-1] == 'f' || buf[len-1] == 'F')) buf[len-1] = '\0';
    double v = atof(buf);
    char out[64];
    snprintf(out, sizeof(out), is_float ? "%.9g" : "%.17g", v);
    if (!strpbrk(out, ".eEn")) strcat(out, ".0");   /* "3" -> "3.0" */
    if (is_float) fprintf(o, "    ldc %s\n", out);
    else          fprintf(o, "    ldc2_w %s\n", out);
    free(buf);
}

/* ================== Nạp toán hạng + ép kiểu ================== */
static void emit_conv(int from, int to) {
    char a = cls(from), b = cls(to);
    if (a == b) return;
    if (a == 'I' && b == 'F') fputs("    i2f\n", o);
    else if (a == 'I' && b == 'D') fputs("    i2d\n", o);
    else if (a == 'F' && b == 'D') fputs("    f2d\n", o);
    else if (a == 'D' && b == 'F') fputs("    d2f\n", o);
    else if (a == 'F' && b == 'I') fputs("    f2i\n", o);
    else if (a == 'D' && b == 'I') fputs("    d2i\n", o);
}

/* Đẩy toán hạng lên stack rồi ép sang kiểu `to` */
static void load_operand(const char *s, int to) {
    int t = operand_type(s);
    int i = find_local(s);
    if (i >= 0) {
        const char *pfx = cls(t) == 'I' ? "i" : cls(t) == 'F' ? "f" : cls(t) == 'D' ? "d" : "a";
        fprintf(o, "    %sload %d\n", pfx, locals[i].index);
    } else {
        switch (cls(t)) {
        case 'A': fputs("    ldc ", o); emit_string_literal(s); fputc('\n', o); break;
        case 'F': emit_real_literal(s, 1); break;
        case 'D': emit_real_literal(s, 0); break;
        default:  emit_int(t == T_CHAR ? char_code(s) : t == T_BOOL ? !strcmp(s, "true") : atoi(s)); break;
        }
    }
    emit_conv(t, to);
}

static void store_var(const char *name) {
    int i = find_local(name);
    if (i < 0) return;
    const char *pfx = cls(locals[i].type) == 'I' ? "i" : cls(locals[i].type) == 'F' ? "f"
                    : cls(locals[i].type) == 'D' ? "d" : "a";
    fprintf(o, "    %sstore %d\n", pfx, locals[i].index);
}

/* ================== Sinh mã cho từng Quadruple ================== */
static int cmp_id = 0;

static void gen_concat(Quad *q) {
    fputs("    new java/lang/StringBuilder\n    dup\n"
          "    invokespecial java/lang/StringBuilder/<init>()V\n", o);
    const char *args[2] = { q->arg1, q->arg2 };
    for (int k = 0; k < 2; k++) {
        int t = operand_type(args[k]);
        load_operand(args[k], t);
        fprintf(o, "    invokevirtual java/lang/StringBuilder/append(%s)Ljava/lang/StringBuilder;\n",
                desc_println(t));
    }
    fputs("    invokevirtual java/lang/StringBuilder/toString()Ljava/lang/String;\n", o);
}

static void gen_compare(Quad *q) {
    const char *op = q->op;
    int ta = operand_type(q->arg1), tb = operand_type(q->arg2);

    if (cls(ta) == 'A' && cls(tb) == 'A') {          /* so sánh chuỗi: == / != */
        load_operand(q->arg1, T_STRING);
        load_operand(q->arg2, T_STRING);
        fputs("    invokevirtual java/lang/String/equals(Ljava/lang/Object;)Z\n", o);
        if (!strcmp(op, "!=")) fputs("    iconst_1\n    ixor\n", o);
        return;
    }
    int common = (cls(ta) == 'D' || cls(tb) == 'D') ? T_DOUBLE
               : (cls(ta) == 'F' || cls(tb) == 'F') ? T_FLOAT : T_INT;
    load_operand(q->arg1, common);
    load_operand(q->arg2, common);

    const char *jmp_i, *jmp_z;      /* nhảy khi điều kiện đúng */
    if      (!strcmp(op, "<"))  { jmp_i = "if_icmplt"; jmp_z = "iflt"; }
    else if (!strcmp(op, ">"))  { jmp_i = "if_icmpgt"; jmp_z = "ifgt"; }
    else if (!strcmp(op, "<=")) { jmp_i = "if_icmple"; jmp_z = "ifle"; }
    else if (!strcmp(op, ">=")) { jmp_i = "if_icmpge"; jmp_z = "ifge"; }
    else if (!strcmp(op, "==")) { jmp_i = "if_icmpeq"; jmp_z = "ifeq"; }
    else                        { jmp_i = "if_icmpne"; jmp_z = "ifne"; }

    int id = cmp_id++;
    if (cls(common) == 'I') {
        fprintf(o, "    %s CMP%d_T\n", jmp_i, id);
    } else {
        int want_g = !strcmp(op, "<") || !strcmp(op, "<=");   /* NaN -> điều kiện sai */
        fprintf(o, "    %s%s\n", cls(common) == 'F' ? "fcmp" : "dcmp", want_g ? "g" : "l");
        fprintf(o, "    %s CMP%d_T\n", jmp_z, id);
    }
    fprintf(o, "    iconst_0\n    goto CMP%d_E\nCMP%d_T:\n    iconst_1\nCMP%d_E:\n", id, id, id);
}

static void gen_binary(Quad *q) {
    const char *op = q->op;
    int rt = tac_get_var_type(q->result);
    int rc = cls(rt);

    if (!strcmp(op, "<") || !strcmp(op, ">") || !strcmp(op, "<=") || !strcmp(op, ">=") ||
        !strcmp(op, "==") || !strcmp(op, "!=")) {
        gen_compare(q);
    } else if (!strcmp(op, "+") && rc == 'A') {
        gen_concat(q);
    } else if (!strcmp(op, "**")) {
        load_operand(q->arg1, T_DOUBLE);
        load_operand(q->arg2, T_DOUBLE);
        fputs("    invokestatic java/lang/Math/pow(DD)D\n", o);
        emit_conv(T_DOUBLE, rt);
    } else if (!strcmp(op, "<<") || !strcmp(op, ">>")) {
        load_operand(q->arg1, T_INT);
        load_operand(q->arg2, T_INT);
        fputs(!strcmp(op, "<<") ? "    ishl\n" : "    ishr\n", o);
    } else if (!strcmp(op, "&") || !strcmp(op, "&&") ||
               !strcmp(op, "|") || !strcmp(op, "||") || !strcmp(op, "^")) {
        load_operand(q->arg1, T_INT);
        load_operand(q->arg2, T_INT);
        fputs((!strcmp(op, "&") || !strcmp(op, "&&")) ? "    iand\n"
              : (!strcmp(op, "|") || !strcmp(op, "||")) ? "    ior\n" : "    ixor\n", o);
    } else {                                           /* + - * / % */
        const char *name = !strcmp(op, "+") ? "add" : !strcmp(op, "-") ? "sub" :
                           !strcmp(op, "*") ? "mul" : !strcmp(op, "/") ? "div" : "rem";
        const char p = rc == 'F' ? 'f' : rc == 'D' ? 'd' : 'i';
        load_operand(q->arg1, rt);
        load_operand(q->arg2, rt);
        fprintf(o, "    %c%s\n", p, name);
    }
    store_var(q->result);
}

static void gen_quad(Quad *q) {
    const char *op = q->op;
    fprintf(o, "    ; %s %s %s %s\n", op,
            q->arg1 ? q->arg1 : "-", q->arg2 ? q->arg2 : "-", q->result ? q->result : "-");

    if (!strcmp(op, "label")) {
        fprintf(o, "%s:\n", q->result);
    } else if (!strcmp(op, "goto")) {
        fprintf(o, "    goto %s\n", q->result);
    } else if (!strcmp(op, "ifFalse")) {
        load_operand(q->arg1, T_INT);
        fprintf(o, "    ifeq %s\n", q->result);
    } else if (!strcmp(op, "if")) {
        load_operand(q->arg1, T_INT);
        fprintf(o, "    ifne %s\n", q->result);
    } else if (!strcmp(op, "print")) {
        int t = q->result_type != T_ERR ? q->result_type : operand_type(q->arg1);
        fputs("    getstatic java/lang/System/out Ljava/io/PrintStream;\n", o);
        load_operand(q->arg1, t);
        fprintf(o, "    invokevirtual java/io/PrintStream/println(%s)V\n", desc_println(t));
    } else if (!strcmp(op, "=")) {
        int rt = tac_get_var_type(q->result);
        load_operand(q->arg1, rt);
        store_var(q->result);
    } else if (!q->arg2) {                             /* phép toán một ngôi */
        int rt = tac_get_var_type(q->result);
        if (!strcmp(op, "!")) {
            load_operand(q->arg1, T_INT);
            fputs("    iconst_1\n    ixor\n", o);
        } else {                                       /* "-" */
            load_operand(q->arg1, rt);
            fprintf(o, "    %cneg\n", cls(rt) == 'F' ? 'f' : cls(rt) == 'D' ? 'd' : 'i');
        }
        store_var(q->result);
    } else {
        gen_binary(q);
    }
}

void generate_jasmin(Quad *head, FILE *out, const char *class_name) {
    o = out;
    cmp_id = 0;
    build_locals();

    fprintf(o, "; Sinh tự động bởi trình biên dịch UPL (Req 3: TAC -> Jasmin / Java bytecode)\n");
    fprintf(o, ".class public %s\n.super java/lang/Object\n\n", class_name);
    fputs(".method public <init>()V\n    aload_0\n"
          "    invokespecial java/lang/Object/<init>()V\n    return\n.end method\n\n", o);
    fputs(".method public static main([Ljava/lang/String;)V\n", o);
    fprintf(o, "    .limit stack 16\n    .limit locals %d\n\n", next_index);

    /* Khởi tạo mọi local (biến UPL + biến tạm) để bộ kiểm chứng JVM không báo lỗi
       khi biến được khai báo không có giá trị khởi tạo. */
    fputs("    ; --- khởi tạo giá trị mặc định cho các biến ---\n", o);
    for (int i = 0; i < n_locals; i++) {
        switch (cls(locals[i].type)) {
        case 'F': fputs("    fconst_0\n", o); break;
        case 'D': fputs("    dconst_0\n", o); break;
        case 'A': fputs("    ldc \"\"\n", o); break;
        default:  fputs("    iconst_0\n", o); break;
        }
        const char *pfx = cls(locals[i].type) == 'I' ? "i" : cls(locals[i].type) == 'F' ? "f"
                        : cls(locals[i].type) == 'D' ? "d" : "a";
        fprintf(o, "    %sstore %d    ; %s : %s\n", pfx, locals[i].index, locals[i].name,
                type_name(locals[i].type));
    }
    fputs("\n", o);

    for (Quad *q = head; q; q = q->next) gen_quad(q);

    fputs("\n    return\n.end method\n", o);
    free(locals); locals = NULL; n_locals = 0;
}
