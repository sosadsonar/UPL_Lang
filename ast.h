#ifndef AST_H
#define AST_H
#include <stdio.h>

typedef enum {
    N_PROGRAM, N_BLOCK, N_DECL, N_ASSIGN, N_IF, N_DOWHILE, N_FOR, N_PRINT,
    N_BINOP, N_UNOP, N_ID, N_NUM, N_BOOL, N_REAL, N_CHAR, N_STR
} NodeKind;

typedef enum { T_INT = 0, T_BOOL = 1, T_FLOAT = 2, T_DOUBLE = 3, T_CHAR = 4, T_STRING = 5,
               T_ERR = -1 } VarType;
const char *type_name(int t);

/* Một nút AST. Danh sách câu lệnh được nối với nhau bằng con trỏ `next`. */
typedef struct Node {
    NodeKind kind;
    int line;
    char *str;          /* tên biến / literal bool            */
    const char *op;     /* toán tử (BinOp, UnOp, Assign)      */
    int num;            /* giá trị số, hoặc kiểu của Decl     */
    struct Node *c[4];  /* các con                            */
    struct Node *next;  /* câu lệnh kế tiếp trong danh sách   */
} Node;

Node *mk_node(NodeKind k, int line);
Node *mk_program(int line, Node *stmts);
Node *mk_block(int line, Node *stmts);
Node *mk_decl(int line, int type, char *name, Node *init);
Node *mk_assign(int line, char *name, const char *op, Node *e);
Node *mk_if(int line, Node *cond, Node *th, Node *el);
Node *mk_dowhile(int line, Node *body, Node *cond);
Node *mk_for(int line, Node *init, Node *cond, Node *upd, Node *body);
Node *mk_print(int line, Node *e);
Node *mk_binop(int line, const char *op, Node *l, Node *r);
Node *mk_unop(int line, const char *op, Node *e);
Node *mk_id(int line, char *name);
Node *mk_num(int line, int v);
Node *mk_bool(int line, char *lit);
Node *mk_real(int line, int type, char *lit);   /* type: T_FLOAT / T_DOUBLE */
Node *mk_char(int line, char *lit);
Node *mk_str(int line, char *lit);
Node *list_append(Node *list, Node *n);   /* chấp nhận n == NULL */

void print_ast(Node *root, FILE *out);
void free_ast(Node *n);
extern int check_types;                   /* 1: bật kiểm tra kiểu (--types) */
int  semantic_check(Node *root);          /* trả về số lỗi ngữ nghĩa/kiểu */

#endif
