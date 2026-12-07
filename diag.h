#ifndef DIAG_H
#define DIAG_H
#include <stdio.h>
#include "tac.h"

/* Thu thập lỗi + bảng ký hiệu của một lần biên dịch và ghi tệp .log (JSON). */

/* code: LEX, SYN, AST, SEM, TAC, JVM, OPT, OTH; line <= 0 nghĩa là không xác định (null) */
void diag_error(const char *code, int line, const char *fmt, ...);
int  diag_count(void);

/* Ký hiệu khai báo hợp lệ; id (v1, v2, ...) được cấp theo thứ tự khai báo */
void diag_symbol(const char *name, int type, int scope, int line);

/* have_symbols = 0 -> "symbols": null ; have_tac = 0 -> "tac": null */
void diag_write_log(FILE *out, const char *source, int have_symbols, int have_tac, Quad *tac);

#endif
