#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tac.h"

/* ---------------- Quản lý danh sách Quadruple ---------------- */
static Quad *q_head = NULL, *q_tail = NULL;
static int temp_count = 0;
static int label_count = 0;
static int var_count = 0;

/* ---------------- Quản lý bảng kiểu dữ liệu biến nội bộ ---------------- */
static TacVarInfo *var_table = NULL;

static void register_var_type(const char *name, int type) {
    if (!name) return;
    for (TacVarInfo *p = var_table; p; p = p->next) {
        if (strcmp(p->name, name) == 0) {
            p->type = type;
            return;
        }
    }
    TacVarInfo *v = calloc(1, sizeof(TacVarInfo));
    v->name = strdup(name);
    v->type = type;
    v->next = var_table;
    var_table = v;
}

int tac_get_var_type(const char *internal_name) {
    if (!internal_name) return T_ERR;
    for (TacVarInfo *p = var_table; p; p = p->next) {
        if (strcmp(p->name, internal_name) == 0) return p->type;
    }
    return T_ERR;
}

const TacVarInfo *tac_get_var_table(void) {
    return var_table;
}

/* ---------------- Quản lý Scope khi sinh TAC ---------------- */
typedef struct TacSym {
    char *orig_name;     /* Tên gốc trong source code (vd: x) */
    char *internal_name; /* Tên nội bộ kèm scope_id (vd: v1, v2), trùng id trong bảng ký hiệu */
    int type;
    struct TacSym *next;
} TacSym;

typedef struct TacScope {
    TacSym *syms;
    struct TacScope *up;
} TacScope;

static TacScope *cur_scope = NULL;

static void tac_push_scope(void) {
    TacScope *s = calloc(1, sizeof(TacScope));
    s->up = cur_scope;
    cur_scope = s;
}

static void tac_pop_scope(void) {
    TacScope *s = cur_scope;
    cur_scope = s->up;
    TacSym *p = s->syms;
    while (p) {
        TacSym *nx = p->next;
        free(p->orig_name);
        free(p->internal_name);
        free(p);
        p = nx;
    }
    free(s);
}

static TacSym *tac_declare(const char *name, int type) {
    TacSym *y = calloc(1, sizeof(TacSym));
    y->orig_name = strdup(name);
    char buf[128];
    snprintf(buf, sizeof(buf), "v%d", ++var_count);
    y->internal_name = strdup(buf);
    y->type = type;
    y->next = cur_scope->syms;
    cur_scope->syms = y;

    register_var_type(y->internal_name, type);
    return y;
}

static TacSym *tac_lookup(const char *name) {
    for (TacScope *s = cur_scope; s; s = s->up) {
        for (TacSym *p = s->syms; p; p = p->next) {
            if (strcmp(p->orig_name, name) == 0) return p;
        }
    }
    return NULL;
}

/* ---------------- Hàm tiện ích tạo Temp, Label, Quad ---------------- */
static char *new_temp(int type) {
    char buf[32];
    snprintf(buf, sizeof(buf), "t%d", ++temp_count);
    char *t = strdup(buf);
    register_var_type(t, type);
    return t;
}

static char *new_label(void) {
    char buf[32];
    snprintf(buf, sizeof(buf), "L%d", ++label_count);
    return strdup(buf);
}

static void emit(const char *op, const char *arg1, const char *arg2, const char *res, int res_type) {
    Quad *q = calloc(1, sizeof(Quad));
    q->op = op ? strdup(op) : NULL;
    q->arg1 = arg1 ? strdup(arg1) : NULL;
    q->arg2 = arg2 ? strdup(arg2) : NULL;
    q->result = res ? strdup(res) : NULL;
    q->result_type = res_type;
    if (!q_head) q_head = q_tail = q;
    else { q_tail->next = q; q_tail = q; }
}

/* Suy kiểu biểu thức cho TAC (đồng bộ với quy tắc trong ast.c) */
static int infer_expr_type(Node *e) {
    if (!e) return T_ERR;
    switch (e->kind) {
    case N_ID: {
        TacSym *y = tac_lookup(e->str);
        return y ? y->type : T_INT;
    }
    case N_NUM:  return T_INT;
    case N_BOOL: return T_BOOL;
    case N_REAL: return e->num;
    case N_CHAR: return T_CHAR;
    case N_STR:  return T_STRING;
    case N_UNOP:
        return strcmp(e->op, "!") == 0 ? T_BOOL : infer_expr_type(e->c[0]);
    case N_BINOP: {
        const char *op = e->op;
        if (!strcmp(op, "||") || !strcmp(op, "&&") ||
            !strcmp(op, "==") || !strcmp(op, "!=") ||
            !strcmp(op, "<")  || !strcmp(op, ">")  ||
            !strcmp(op, "<=") || !strcmp(op, ">=")) {
            return T_BOOL;
        }
        int a = infer_expr_type(e->c[0]);
        int b = infer_expr_type(e->c[1]);
        if (a == T_STRING || b == T_STRING) return T_STRING;
        if (a == T_DOUBLE || b == T_DOUBLE) return T_DOUBLE;
        if (a == T_FLOAT  || b == T_FLOAT)  return T_FLOAT;
        return T_INT;
    }
    default: return T_ERR;
    }
}

/* ---------------- Duyệt AST sinh TAC ---------------- */
static char *gen_expr(Node *e) {
    if (!e) return NULL;
    char buf[64];

    switch (e->kind) {
    case N_ID: {
        TacSym *y = tac_lookup(e->str);
        return strdup(y ? y->internal_name : e->str);
    }
    case N_NUM:
        snprintf(buf, sizeof(buf), "%d", e->num);
        return strdup(buf);
    case N_BOOL:
    case N_REAL:
    case N_CHAR:
    case N_STR:
        return strdup(e->str);
    case N_UNOP: {
        char *v = gen_expr(e->c[0]);
        int t = infer_expr_type(e);
        char *tmp = new_temp(t);
        emit(e->op, v, NULL, tmp, t);
        free(v);
        return tmp;
    }
    case N_BINOP: {
        char *l = gen_expr(e->c[0]);
        char *r = gen_expr(e->c[1]);
        int t = infer_expr_type(e);
        char *tmp = new_temp(t);
        emit(e->op, l, r, tmp, t);
        free(l);
        free(r);
        return tmp;
    }
    default:
        return NULL;
    }
}

static void gen_stmt(Node *s);
static void gen_scoped(Node *s) {
    if (!s) return;
    tac_push_scope();
    gen_stmt(s);
    tac_pop_scope();
}

static void gen_stmt(Node *s) {
    if (!s) return;

    switch (s->kind) {
    case N_DECL: {
        /* Đánh giá biểu thức khởi tạo trước khi đăng ký biến vào scope (giống semantic_check) */
        char *init_val = s->c[0] ? gen_expr(s->c[0]) : NULL;
        TacSym *y = tac_declare(s->str, s->num);
        if (init_val) {
            emit("=", init_val, NULL, y->internal_name, y->type);
            free(init_val);
        }
        break;
    }
    case N_ASSIGN: {
        TacSym *y = tac_lookup(s->str);
        const char *target = y ? y->internal_name : s->str;
        int t = y ? y->type : T_INT;
        char *rhs = gen_expr(s->c[0]);

        if (strcmp(s->op, "=") == 0) {
            emit("=", rhs, NULL, target, t);
        } else {
            /* Xử lý <<= và >>= thành phép toán 2 ngôi + phép gán */
            const char *bin_op = (strcmp(s->op, "<<=") == 0) ? "<<" : ">>";
            char *tmp = new_temp(t);
            emit(bin_op, target, rhs, tmp, t);
            emit("=", tmp, NULL, target, t);
            free(tmp);
        }
        free(rhs);
        break;
    }
    case N_IF: {
        char *cond = gen_expr(s->c[0]);
        if (!s->c[2]) {
            /* if (cond) then S1 */
            char *l_end = new_label();
            emit("ifFalse", cond, NULL, l_end, T_ERR);
            gen_scoped(s->c[1]);
            emit("label", NULL, NULL, l_end, T_ERR);
            free(l_end);
        } else {
            /* if (cond) then S1 else S2 */
            char *l_else = new_label();
            char *l_end  = new_label();
            emit("ifFalse", cond, NULL, l_else, T_ERR);
            gen_scoped(s->c[1]);
            emit("goto", NULL, NULL, l_end, T_ERR);
            emit("label", NULL, NULL, l_else, T_ERR);
            gen_scoped(s->c[2]);
            emit("label", NULL, NULL, l_end, T_ERR);
            free(l_else);
            free(l_end);
        }
        free(cond);
        break;
    }
    case N_DOWHILE: {
        char *l_start = new_label();
        emit("label", NULL, NULL, l_start, T_ERR);
        gen_scoped(s->c[0]);
        char *cond = gen_expr(s->c[1]);
        emit("if", cond, NULL, l_start, T_ERR);
        free(cond);
        free(l_start);
        break;
    }
    case N_FOR: {
        tac_push_scope();
        gen_stmt(s->c[0]);                 /* init */
        char *l_cond = new_label();
        char *l_end  = new_label();
        emit("label", NULL, NULL, l_cond, T_ERR);
        if (s->c[1]) {
            char *cond = gen_expr(s->c[1]); /* cond */
            emit("ifFalse", cond, NULL, l_end, T_ERR);
            free(cond);
        }
        gen_scoped(s->c[3]);               /* body */
        gen_stmt(s->c[2]);                 /* update */
        emit("goto", NULL, NULL, l_cond, T_ERR);
        emit("label", NULL, NULL, l_end, T_ERR);
        free(l_cond);
        free(l_end);
        tac_pop_scope();
        break;
    }
    case N_PRINT: {
        int t = infer_expr_type(s->c[0]);
        char *val = gen_expr(s->c[0]);
        emit("print", val, NULL, NULL, t); /* Lưu kiểu của biểu thức in để Req 3 gọi println(I/Z/...) */
        free(val);
        break;
    }
    case N_BLOCK:
        tac_push_scope();
        for (Node *p = s->c[0]; p; p = p->next) gen_stmt(p);
        tac_pop_scope();
        break;
    default:
        break;
    }
}

Quad *generate_tac(Node *root) {
    q_head = q_tail = NULL;
    temp_count = 0;
    label_count = 0;
    var_count = 0;
    cur_scope = NULL;

    if (!root) return NULL;
    tac_push_scope();
    for (Node *p = root->c[0]; p; p = p->next) gen_stmt(p);
    tac_pop_scope();
    return q_head;
}

/* ---------------- In TAC ra file / màn hình ---------------- */
void print_tac(Quad *head, FILE *out) {
    fprintf(out, "=== THREE-ADDRESS CODE (TEXTUAL FORM) ===\n");
    for (Quad *q = head; q; q = q->next) {
        if (strcmp(q->op, "label") == 0) {
            fprintf(out, "%s:\n", q->result);
        } else if (strcmp(q->op, "goto") == 0) {
            fprintf(out, "    goto %s\n", q->result);
        } else if (strcmp(q->op, "ifFalse") == 0) {
            fprintf(out, "    ifFalse %s goto %s\n", q->arg1, q->result);
        } else if (strcmp(q->op, "if") == 0) {
            fprintf(out, "    if %s goto %s\n", q->arg1, q->result);
        } else if (strcmp(q->op, "print") == 0) {
            fprintf(out, "    print %s\n", q->arg1);
        } else if (strcmp(q->op, "=") == 0) {
            fprintf(out, "    %s = %s\n", q->result, q->arg1);
        } else if (!q->arg2) {
            fprintf(out, "    %s = %s %s\n", q->result, q->op, q->arg1);
        } else {
            fprintf(out, "    %s = %s %s %s\n", q->result, q->arg1, q->op, q->arg2);
        }
    }

    fprintf(out, "\n=== QUADRUPLES TABLE & TYPE INFO ===\n");
    fprintf(out, "%-5s | %-8s | %-10s | %-10s | %-10s | %-10s\n",
            "Idx", "Op", "Arg1", "Arg2", "Result", "Type");
    fprintf(out, "------------------------------------------------------------------\n");
    int idx = 0;
    for (Quad *q = head; q; q = q->next, idx++) {
        const char *t_str = (q->result_type == T_ERR) ? "-" : type_name(q->result_type);
        fprintf(out, "%-5d | %-8s | %-10s | %-10s | %-10s | %-10s\n",
                idx,
                q->op ? q->op : "-",
                q->arg1 ? q->arg1 : "-",
                q->arg2 ? q->arg2 : "-",
                q->result ? q->result : "-",
                t_str);
    }
}

const char *tac_op_name(const Quad *q) {
    static const struct { const char *op, *name; } map[] = {
        {"=", "ASSIGN"}, {"+", "ADD"}, {"-", "SUB"}, {"*", "MUL"}, {"/", "DIV"}, {"%", "MOD"},
        {"**", "POW"}, {"<<", "SHL"}, {">>", "SHR"}, {"&", "BAND"}, {"|", "BOR"}, {"^", "XOR"},
        {"&&", "AND"}, {"||", "OR"}, {"!", "NOT"}, {"==", "EQ"}, {"!=", "NE"},
        {"<", "LT"}, {">", "GT"}, {"<=", "LE"}, {">=", "GE"},
        {"label", "LABEL"}, {"goto", "GOTO"}, {"ifFalse", "IF_FALSE"}, {"if", "IF_TRUE"},
        {"print", "PRINT"},
    };
    if (!strcmp(q->op, "-") && !q->arg2) return "NEG";
    for (size_t i = 0; i < sizeof map / sizeof map[0]; i++)
        if (!strcmp(q->op, map[i].op)) return map[i].name;
    return q->op;
}

void free_tac(Quad *head) {
    while (head) {
        Quad *nx = head->next;
        free(head->op);
        free(head->arg1);
        free(head->arg2);
        free(head->result);
        free(head);
        head = nx;
    }
    while (var_table) {
        TacVarInfo *nx = var_table->next;
        free(var_table->name);
        free(var_table);
        var_table = nx;
    }
}