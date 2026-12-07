#ifndef TAC_H
#define TAC_H

#include <stdio.h>
#include "ast.h"

/* Cấu trúc một lệnh TAC dạng Quadruple */
typedef struct Quad {
    char *op;           /* Toán tử / mã lệnh: +, -, *, =, label, goto, ifFalse, print... */
    char *arg1;         /* Toán hạng 1 */
    char *arg2;         /* Toán hạng 2 */
    char *result;       /* Biến đích hoặc nhãn đích */
    int result_type;    /* Kiểu dữ liệu của result (T_INT, T_BOOL, ...) phục vụ Req 3 */
    struct Quad *next;
} Quad;

/* Bảng lưu kiểu dữ liệu của tất cả biến nội bộ (v1, v2...) và biến tạm (t1, t2...) */
typedef struct TacVarInfo {
    char *name;         /* Tên định danh nội bộ (vd: v1, t1) */
    int type;           /* VarType: T_INT, T_BOOL, T_FLOAT, ... */
    struct TacVarInfo *next;
} TacVarInfo;

/* Sinh danh sách Quadruple từ cây AST (đã qua semantic_check) */
Quad *generate_tac(Node *root);

/* Tra cứu kiểu dữ liệu của biến nội bộ hoặc biến tạm (dùng cho Req 3) */
int tac_get_var_type(const char *internal_name);

/* Trả về toàn bộ bảng kiểu (danh sách liên kết, mới nhất ở đầu) - dùng để cấp phát local cho JVM */
const TacVarInfo *tac_get_var_table(void);

/* Xuất TAC dạng văn bản và dạng bảng Quadruples ra file/stdout */
void print_tac(Quad *head, FILE *out);

/* Tên toán tử dùng trong tệp .log: ASSIGN, ADD, PRINT, ... */
const char *tac_op_name(const Quad *q);

/* Giải phóng bộ nhớ */
void free_tac(Quad *head);

#endif