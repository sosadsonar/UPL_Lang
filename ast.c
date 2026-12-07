#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "diag.h"

/* ------------------------- Xây dựng AST ------------------------- */
const char *type_name(int t) {
    switch (t) {
    case T_INT: return "int";     case T_BOOL: return "bool";
    case T_FLOAT: return "float"; case T_DOUBLE: return "double";
    case T_CHAR: return "char";   case T_STRING: return "string";
    default: return "?";
    }
}
Node *mk_node(NodeKind k, int line) {
    Node *n = calloc(1, sizeof(Node));
    n->kind = k; n->line = line;
    return n;
}
Node *mk_program(int line, Node *s) { Node *n = mk_node(N_PROGRAM, line); n->c[0] = s; return n; }
Node *mk_block(int line, Node *s)   { Node *n = mk_node(N_BLOCK, line);   n->c[0] = s; return n; }
Node *mk_decl(int line, int type, char *name, Node *init) {
    Node *n = mk_node(N_DECL, line);
    n->num = type; n->str = name; n->c[0] = init; return n;
}
Node *mk_assign(int line, char *name, const char *op, Node *e) {
    Node *n = mk_node(N_ASSIGN, line);
    n->str = name; n->op = op; n->c[0] = e; return n;
}
Node *mk_if(int line, Node *cond, Node *th, Node *el) {
    Node *n = mk_node(N_IF, line);
    n->c[0] = cond; n->c[1] = th; n->c[2] = el; return n;
}
Node *mk_dowhile(int line, Node *body, Node *cond) {
    Node *n = mk_node(N_DOWHILE, line);
    n->c[0] = body; n->c[1] = cond; return n;
}
Node *mk_for(int line, Node *init, Node *cond, Node *upd, Node *body) {
    Node *n = mk_node(N_FOR, line);
    n->c[0] = init; n->c[1] = cond; n->c[2] = upd; n->c[3] = body; return n;
}
Node *mk_print(int line, Node *e) { Node *n = mk_node(N_PRINT, line); n->c[0] = e; return n; }
Node *mk_binop(int line, const char *op, Node *l, Node *r) {
    Node *n = mk_node(N_BINOP, line); n->op = op; n->c[0] = l; n->c[1] = r; return n;
}
Node *mk_unop(int line, const char *op, Node *e) {
    Node *n = mk_node(N_UNOP, line); n->op = op; n->c[0] = e; return n;
}
Node *mk_id(int line, char *name)  { Node *n = mk_node(N_ID, line);   n->str = name; return n; }
Node *mk_num(int line, int v)      { Node *n = mk_node(N_NUM, line);  n->num = v;    return n; }
Node *mk_bool(int line, char *lit) { Node *n = mk_node(N_BOOL, line); n->str = lit;  return n; }

Node *mk_real(int line, int type, char *lit) { Node *n = mk_node(N_REAL, line); n->num = type; n->str = lit; return n; }
Node *mk_char(int line, char *lit) { Node *n = mk_node(N_CHAR, line); n->str = lit; return n; }
Node *mk_str(int line, char *lit)  { Node *n = mk_node(N_STR, line);  n->str = lit; return n; }

Node *list_append(Node *list, Node *n) {
    if (!n) return list;
    if (!list) return n;
    Node *p = list;
    while (p->next) p = p->next;
    p->next = n;
    return list;
}

void free_ast(Node *n) {
    while (n) {
        Node *nx = n->next;
        for (int i = 0; i < 4; i++) free_ast(n->c[i]);
        free(n->str);
        free(n);
        n = nx;
    }
}

/* ------------------------- In AST dạng cây ------------------------- */
static void describe(Node *n, char *buf, size_t sz) {
    switch (n->kind) {
    case N_PROGRAM: snprintf(buf, sz, "Program"); break;
    case N_BLOCK:   snprintf(buf, sz, "Block  (dòng %d)", n->line); break;
    case N_DECL:    snprintf(buf, sz, "Decl %s %s  (dòng %d)",  type_name(n->num), n->str, n->line); break;
    case N_ASSIGN:  snprintf(buf, sz, "Assign %s %s  (dòng %d)", n->str, n->op, n->line); break;
    case N_IF:      snprintf(buf, sz, "If  (dòng %d)", n->line); break;
    case N_DOWHILE: snprintf(buf, sz, "DoWhile  (dòng %d)", n->line); break;
    case N_FOR:     snprintf(buf, sz, "For  (dòng %d)", n->line); break;
    case N_PRINT:   snprintf(buf, sz, "Print  (dòng %d)", n->line); break;
    case N_BINOP:   snprintf(buf, sz, "BinOp %s", n->op); break;
    case N_UNOP:    snprintf(buf, sz, "UnOp %s", n->op); break;
    case N_ID:      snprintf(buf, sz, "Id %s", n->str); break;
    case N_NUM:     snprintf(buf, sz, "Num %d", n->num); break;
    case N_BOOL:    snprintf(buf, sz, "Bool %s", n->str); break;
    case N_REAL:    snprintf(buf, sz, "%s %s", n->num == T_FLOAT ? "Float" : "Double", n->str); break;
    case N_CHAR:    snprintf(buf, sz, "Char %s", n->str); break;
    case N_STR:     snprintf(buf, sz, "String %s", n->str); break;
    }
}

typedef struct { const char *role; Node *node; } Kid;

static int kids_of(Node *n, Kid *k) {
    int m = 0;
    switch (n->kind) {
    case N_PROGRAM: case N_BLOCK:
        for (Node *s = n->c[0]; s; s = s->next) k[m++] = (Kid){NULL, s};
        break;
    case N_DECL:    if (n->c[0]) k[m++] = (Kid){"init", n->c[0]}; break;
    case N_ASSIGN:  k[m++] = (Kid){"value", n->c[0]}; break;
    case N_IF:
        k[m++] = (Kid){"cond", n->c[0]};
        k[m++] = (Kid){"then", n->c[1]};
        if (n->c[2]) k[m++] = (Kid){"else", n->c[2]};
        break;
    case N_DOWHILE:
        k[m++] = (Kid){"body", n->c[0]};
        k[m++] = (Kid){"cond", n->c[1]};
        break;
    case N_FOR:
        k[m++] = (Kid){"init",   n->c[0]};
        k[m++] = (Kid){"cond",   n->c[1]};
        k[m++] = (Kid){"update", n->c[2]};
        k[m++] = (Kid){"body",   n->c[3]};
        break;
    case N_PRINT:   k[m++] = (Kid){NULL, n->c[0]}; break;
    case N_BINOP:   k[m++] = (Kid){NULL, n->c[0]}; k[m++] = (Kid){NULL, n->c[1]}; break;
    case N_UNOP:    k[m++] = (Kid){NULL, n->c[0]}; break;
    default: break;
    }
    return m;
}

static void print_rec(Node *n, const char *role, const char *prefix, int last, int root, FILE *out) {
    char label[160];
    if (n) describe(n, label, sizeof label); else snprintf(label, sizeof label, "(trống)");
    if (root) fprintf(out, "%s\n", label);
    else      fprintf(out, "%s%s%s%s%s\n", prefix, last ? "└── " : "├── ",
                      role ? role : "", role ? ": " : "", label);
    if (!n) return;

    char np[512];
    snprintf(np, sizeof np, "%s%s", prefix, root ? "" : (last ? "    " : "│   "));
    size_t cap = 4;                       /* tối đa 4 con, trừ Program/Block */
    if (n->kind == N_PROGRAM || n->kind == N_BLOCK)
        for (Node *s = n->c[0]; s; s = s->next) cap++;
    Kid *kids = malloc(cap * sizeof *kids);
    int m = kids_of(n, kids);
    for (int i = 0; i < m; i++)
        print_rec(kids[i].node, kids[i].role, np, i == m - 1, 0, out);
    free(kids);
}

void print_ast(Node *root, FILE *out) { print_rec(root, NULL, "", 1, 1, out); }

/* ------------------- Kiểm tra khai báo biến (+ kiểm tra kiểu) ------------------- */
typedef struct Sym { char *name; int type; struct Sym *next; } Sym;
typedef struct Scope { Sym *syms; struct Scope *up; int id; } Scope;   /* id < 0: chưa có biến nào */

static Scope *cur;
static int sem_errors;
static int next_scope_id;     /* S0 là phạm vi toàn cục */

static void push_scope(void) { Scope *s = calloc(1, sizeof *s); s->up = cur; s->id = -1; cur = s; }
static void pop_scope(void) {
    Scope *s = cur; cur = s->up;
    for (Sym *p = s->syms; p; ) { Sym *q = p->next; free(p); p = q; }
    free(s);
}
static Sym *find_in(Scope *s, const char *name) {
    for (Sym *p = s->syms; p; p = p->next) if (!strcmp(p->name, name)) return p;
    return NULL;
}
static Sym *lookup(const char *name) {
    for (Scope *s = cur; s; s = s->up) { Sym *y = find_in(s, name); if (y) return y; }
    return NULL;
}
#define sem_err(line, ...) do { diag_error("SEM", line, __VA_ARGS__); sem_errors++; } while (0)

/* --- quy tắc kiểu --- */
static int is_num(int t)  { return t == T_INT || t == T_FLOAT || t == T_DOUBLE; }
static int is_intl(int t) { return t == T_INT || t == T_CHAR; }       /* char dùng như số nguyên */
static int rank(int t)    { return t == T_DOUBLE ? 3 : t == T_FLOAT ? 2 : 1; }
static int arith_type(int a, int b) {                                   /* nới rộng int < float < double */
    if (a == T_CHAR) a = T_INT;
    if (b == T_CHAR) b = T_INT;
    return rank(a) >= rank(b) ? a : b;
}
static int numeric(int t) { return is_num(t) || t == T_CHAR; }

/* gán giá trị kiểu `src` cho biến kiểu `dst` có hợp lệ không */
static int assignable(int dst, int src) {
    if (dst == src) return 1;
    switch (dst) {
    case T_DOUBLE: return src == T_FLOAT || src == T_INT || src == T_CHAR;
    case T_FLOAT:  return src == T_INT || src == T_CHAR;
    case T_INT:    return src == T_CHAR;
    default:       return 0;       /* bool, char, string chỉ nhận đúng kiểu của nó */
    }
}

static int type_of(Node *e);

static int bin_type(Node *e, int a, int b) {
    const char *op = e->op;
    if (a == T_ERR || b == T_ERR) return T_ERR;       /* đã báo lỗi ở nơi khác */
    #define BAD() do { sem_err(e->line, "Type mismatch: operator '%s' cannot be applied to (%s, %s)", \
        op, type_name(a), type_name(b)); return T_ERR; } while (0)
    if (!strcmp(op, "||") || !strcmp(op, "&&")) { if (a == T_BOOL && b == T_BOOL) return T_BOOL; BAD(); }
    if (!strcmp(op, "+") && a == T_STRING && b == T_STRING) return T_STRING;          /* nối chuỗi */
    if (!strcmp(op, "+") || !strcmp(op, "-") || !strcmp(op, "*") || !strcmp(op, "/") || !strcmp(op, "**")) {
        if (numeric(a) && numeric(b)) return arith_type(a, b);
        BAD();
    }
    if (!strcmp(op, "%") || !strcmp(op, "<<") || !strcmp(op, ">>")) {
        if (is_intl(a) && is_intl(b)) return T_INT;
        BAD();
    }
    if (!strcmp(op, "&") || !strcmp(op, "|") || !strcmp(op, "^")) {
        if (a == T_BOOL && b == T_BOOL) return T_BOOL;
        if (is_intl(a) && is_intl(b)) return T_INT;
        BAD();
    }
    if (!strcmp(op, "==") || !strcmp(op, "!=")) {
        if ((numeric(a) && numeric(b)) || a == b) return T_BOOL;
        BAD();
    }
    /* > >= < <= */
    if ((numeric(a) && numeric(b)) || (a == T_STRING && b == T_STRING)) return T_BOOL;
    BAD();
    #undef BAD
    return T_ERR;
}

/* Duyệt biểu thức: kiểm tra khai báo và suy kiểu.
   Trả về kiểu của biểu thức (T_ERR nếu không xác định). */
static int type_of(Node *e) {
    if (!e) return T_ERR;
    switch (e->kind) {
    case N_ID: {
        Sym *y = lookup(e->str);
        if (!y) { sem_err(e->line, "Variable %s is not declared", e->str); return T_ERR; }
        return y->type;
    }
    case N_NUM:  return T_INT;
    case N_BOOL: return T_BOOL;
    case N_REAL: return e->num;
    case N_CHAR: return T_CHAR;
    case N_STR:  return T_STRING;
    case N_UNOP: {
        int t = type_of(e->c[0]);
        if (t == T_ERR) return T_ERR;
        if (!strcmp(e->op, "!")) {
            if (t == T_BOOL) return T_BOOL;
            sem_err(e->line, "Type mismatch: operator '!' requires bool, got %s", type_name(t)); return T_ERR;
        }
        if (numeric(t)) return t == T_CHAR ? T_INT : t;
        sem_err(e->line, "Type mismatch: unary '-' requires a numeric type, got %s", type_name(t)); return T_ERR;
    }
    case N_BINOP: {
        int a = type_of(e->c[0]), b = type_of(e->c[1]);
        return bin_type(e, a, b);
    }
    default: return T_ERR;
    }
}

static void need_bool(Node *cond, const char *where) {
    if (!cond) return;
    int t = type_of(cond);
    if (t != T_ERR && t != T_BOOL)
        sem_err(cond->line, "Type mismatch: %s condition must be bool, got %s", where, type_name(t));
}

static void check_assign(int line, int dst, int src) {
    if (dst == T_ERR || src == T_ERR) return;
    if (!assignable(dst, src))
        sem_err(line, "Type mismatch");
}

static void check_stmt(Node *s);
static void check_scoped(Node *s) { push_scope(); check_stmt(s); pop_scope(); }

static void check_stmt(Node *s) {
    if (!s) return;
    switch (s->kind) {
    case N_DECL: {
        int t = s->c[0] ? type_of(s->c[0]) : T_ERR;      /* int x = x + 1  -> x chưa có */
        if (s->c[0]) check_assign(s->line, s->num, t);
        if (find_in(cur, s->str)) {
            sem_err(s->line, "Variable %s is already declared in this scope", s->str);
        } else {
            Sym *y = calloc(1, sizeof *y);
            y->name = s->str; y->type = s->num; y->next = cur->syms; cur->syms = y;
            if (cur->id < 0) cur->id = next_scope_id++;
            diag_symbol(s->str, s->num, cur->id, s->line);
        }
        break;
    }
    case N_ASSIGN: {
        Sym *y = lookup(s->str);
        int t = type_of(s->c[0]);
        if (!y) { sem_err(s->line, "Variable %s is not declared", s->str); break; }
        if (strcmp(s->op, "=") != 0) {            /* <<= và >>= chỉ cho số nguyên */
            if (!is_intl(y->type) || (t != T_ERR && !is_intl(t)))
                sem_err(s->line, "Type mismatch: operator '%s' requires int or char (variable %s)", s->op, s->str);
        } else check_assign(s->line, y->type, t);
        break;
    }
    case N_IF:
        need_bool(s->c[0], "if"); check_scoped(s->c[1]); if (s->c[2]) check_scoped(s->c[2]);
        break;
    case N_DOWHILE:
        check_scoped(s->c[0]); need_bool(s->c[1], "do-while");
        break;
    case N_FOR:
        push_scope();
        check_stmt(s->c[0]); need_bool(s->c[1], "for"); check_stmt(s->c[2]); check_scoped(s->c[3]);
        pop_scope();
        break;
    case N_PRINT:
        type_of(s->c[0]);
        break;
    case N_BLOCK:
        push_scope();
        for (Node *p = s->c[0]; p; p = p->next) check_stmt(p);
        pop_scope();
        break;
    default: break;
    }
}

int semantic_check(Node *root) {
    sem_errors = 0; cur = NULL;
    push_scope();
    cur->id = 0;
    next_scope_id = 1;
    for (Node *p = root->c[0]; p; p = p->next) check_stmt(p);
    pop_scope();
    return sem_errors;
}