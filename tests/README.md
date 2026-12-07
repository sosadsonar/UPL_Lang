# Bộ kiểm thử UPL

## 1. Cách chạy

```bash
./run_tests.sh            # 15 ca CLI, in PASS/FAIL
./run_tests.sh -v         # in đầy đủ lệnh, log, mã thoát, điều kiện
./run_jvm.sh              # 3 chương trình: sinh .j -> .class -> chạy JVM
./collect_results.sh      # sinh lại toàn bộ tests/actual/ và example/
```

`run_tests.sh` kiểm tra **mã thoát** và **chuỗi kết quả bắt buộc**.  
`run_jvm.sh` so sánh output của chương trình Java với `tests/expected/<tên>.out` bằng `diff`.

## 2. Danh sách ca kiểm thử CLI

| Tệp | Mục đích | Kết quả mong đợi | Kết quả thực tế |
|---|---|---|---|
| `ex1_valid.upl` | Chương trình hợp lệ: if/else lồng, for, do-while, `**`, `<<=` | exit 0, in AST, `chương trình hợp lệ` | exit 0, PASS |
| `ex2_syntax_errors.upl` | Nhiều lỗi cú pháp trên nhiều dòng | exit 1, 7 lỗi cú pháp | exit 1, 7 lỗi cú pháp |
| `ex3_lex_errors.upl` | Lỗi từ vựng: `a1b`, `#` | exit 1, 2 lỗi từ vựng | exit 1, 2 lỗi từ vựng + 1 lỗi cú pháp |
| `ex4_missing_end.upl` | Thiếu `end` | exit 1, 1 lỗi cú pháp | exit 1, 1 lỗi cú pháp |
| `ex5_semantic.upl` | Khai báo trùng, dùng biến ngoài phạm vi, gán biến chưa khai báo | exit 1, 3 lỗi ngữ nghĩa | exit 1, 3 lỗi |
| `ex6_recovery_brace.upl` | Phục hồi lỗi trong ngoặc/khối, thiếu `;` | exit 1, 3 lỗi cú pháp | exit 1, 3 lỗi |
| `de_bai.upl` | Chương trình mẫu trong đề | exit 1, 7 lỗi ngữ nghĩa/kiểu | exit 1, 7 lỗi |
| `ex7_types_valid.upl` | Hợp lệ với đủ 6 kiểu, escape, nới rộng, nối chuỗi | exit 0, `chương trình hợp lệ` | exit 0 |
| `ex8_types_lex_errors.upl` | Lỗi từ vựng: `'ab'`, `''`, chuỗi chưa đóng, `3.` | exit 1, 4 lỗi từ vựng | exit 1, 4 lỗi từ vựng + 1 lỗi cú pháp |
| `ex9_types_syntax_errors.upl` | Lỗi cú pháp trong khai báo/biểu thức | exit 1, 6 lỗi cú pháp | exit 1, 6 lỗi |
| `ex10_type_errors.upl` | 14 lỗi kiểu/ngữ nghĩa có chủ đích | exit 1, 14 lỗi | exit 1, 14 lỗi |
| `ex11_types_semantic_ok.upl` | Các phép kiểu hợp lệ | exit 0, `chương trình hợp lệ` | exit 0 |
| `ex1_valid.upl --tac` | Sinh TAC | exit 0, có `QUADRUPLES TABLE` | exit 0 |
| `ex7_types_valid.upl --tac` | TAC với đủ kiểu | exit 0, có `QUADRUPLES TABLE` | exit 0 |
| `ex12_codegen.upl -j` | Sinh Jasmin | exit 0, `Đã sinh Jasmin` | exit 0 |

**Kết quả:** 15/15 PASS.

## 3. Kiểm thử JVM

| Chương trình | Tệp mong đợi | Kết quả |
|---|---|---|
| `ex1_valid.upl` | `tests/expected/ex1_valid.out` | PASS (khớp từng byte) |
| `ex7_types_valid.upl` | `tests/expected/ex7_types_valid.out` | PASS (khớp từng byte) |
| `ex12_codegen.upl` | `tests/expected/ex12_codegen.out` | PASS (khớp từng byte) |

**Kết quả:** 3/3 PASS.

Nội dung mong đợi:

```text
# ex1_valid.out
7
503316494

# ex7_types_valid.out
xin chaodong "trich dan" va \ gach cheo
-106.01536894287128
0
1
2
10.0
x
hello

# ex12_codegen.out
100
7
3
3
15
2
56
14
-14
false
true
true
true
1024
3
3.5
150.5
A
66
abcdA
true
false
0
-3
2
1
0
```

## 4. Kết quả thực tế

Sau khi chạy `./collect_results.sh`:

```text
tests/actual/
├── SUMMARY.txt                 # bảng PASS/FAIL tổng hợp
├── run_tests_verbose.txt       # log đầy đủ run_tests.sh -v
├── cli/*.out                   # stdout + stderr của từng ca CLI
└── jvm/
    ├── run_jvm_verbose.txt
    ├── <tên>.out               # output chương trình Java
    ├── <tên>.compile.log       # log ./upl -j
    ├── <tên>.jasmin.log        # log jasmin
    └── <tên>.j / .class        # mã Jasmin và lớp đã dịch
```

## 5. Ghi chú

- Test lỗi vẫn có thể phát sinh thêm lỗi dây chuyền (ví dụ `ex3`, `ex8`); `run_tests.sh` chỉ yêu cầu đúng mã thoát và số lỗi chính.
- Các chương trình hợp lệ được kiểm tra thêm bằng cách chạy thật trên JVM, không chỉ so khớp chuỗi.
- Không có phần tối ưu hóa (bonus) trong phiên bản này.
