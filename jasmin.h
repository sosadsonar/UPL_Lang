#ifndef JASMIN_H
#define JASMIN_H

#include <stdio.h>
#include "tac.h"

/* Req 3: sinh mã Java Bytecode (định dạng Jasmin, tệp .j) từ danh sách Quadruple.
 * Kiểu của từng toán hạng được truy vấn qua tac_get_var_type() để chọn đúng
 * tập lệnh JVM (iload/fload/dload/aload, iadd/fadd/dadd, println(I/Z/C/F/D/String)...).
 * class_name: tên lớp Java sinh ra (phải trùng tên tệp .class khi chạy `java <class_name>`).
 */
void generate_jasmin(Quad *head, FILE *out, const char *class_name);

#endif
