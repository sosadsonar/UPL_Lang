# Trình biên dịch ngôn ngữ UPL — Nhóm 8

Đồ án xây dựng trình biên dịch cho ngôn ngữ **UPL**: phân tích từ vựng (Flex), phân tích cú pháp (Bison), kiểm tra ngữ nghĩa/kiểu, sinh mã trung gian **TAC** dạng bộ tứ, rồi dịch sang **Java bytecode** qua hợp ngữ **Jasmin** và chạy trên JVM.

| Họ tên | MSSV |
|---|---|
| Ngô Hoàng Nhật | 24021588 |
| Phạm Vân Anh | 22028099 |

## 1. Yêu cầu môi trường

- Linux (Ubuntu/Debian), `gcc`, `make`
- `bison`, `flex`
- Java Runtime Environment (`java`) và `jasmin`

Cài đặt trên Ubuntu:

```bash
sudo apt update
sudo apt install build-essential bison flex default-jdk jasmin-sable
```

Kiểm tra nhanh:

```bash
bison --version | head -1
flex --version
java -version
jasmin -version 2>/dev/null || true
```

## 2. Biên dịch

```bash
make          # tạo ./upl
make clean    # xóa parser.tab.c, parser.tab.h, lex.yy.c, ./upl
```

## 3. Sử dụng

```bash
./upl test01.upl      # sinh test01.tac, test01.j, test01.log (JSON), test01.class cạnh tệp nguồn
java -cp . test01     # chạy chương trình
```

Mã thoát `0` khi biên dịch thành công, khác `0` khi thất bại. Tệp `.log` luôn được ghi; các tệp còn lại chỉ được sinh khi không có lỗi.

Để tạo `.class`, trình biên dịch gọi Jasmin theo thứ tự: biến môi trường `JASMIN_JAR`, tệp `jasmin.jar` cạnh `upl`, lệnh `jasmin` trong `PATH`.

Các cách dùng bổ sung:

```bash
# Phân tích cú pháp + ngữ nghĩa, in AST
./upl tests/ex1_valid.upl

# In thêm mã trung gian TAC (văn bản + bảng bộ tứ)
./upl --tac tests/ex1_valid.upl

# Sinh Jasmin (.j) rồi dịch sang .class và chạy trên JVM
./upl -j build/ex12_codegen.j tests/ex12_codegen.upl
jasmin -d build build/ex12_codegen.j
java -cp build ex12_codegen
```

Cờ dòng lệnh:

| Cờ | Ý nghĩa |
|---|---|
| `--tac` | In TAC (Req 2) |
| `-j <file.j>`, `--jasmin <file.j>` | Sinh mã Jasmin (Req 3) |
| `--class <Tên>` | Đặt tên lớp Java (mặc định theo tên tệp `.j`) |
| `--no-sem` | Bỏ qua kiểm tra ngữ nghĩa |
| `--trace` | In vết phân tích cú pháp Bison ra stderr |

## 4. Chạy bộ kiểm thử

```bash
./run_tests.sh            # 15 ca CLI: PASS/FAIL
./run_tests.sh -v         # in đầy đủ lệnh, log, mã thoát, điều kiện
./run_tests.sh -v -s      # kèm mã nguồn UPL có số dòng
./run_jvm.sh              # biên dịch + chạy 3 chương trình, so với expected/
./collect_results.sh      # sinh lại tests/actual/ và example/ (TAC, .j, .class, javap)
```

Kết quả hiện tại:

- `run_tests.sh`: **15/15 PASS**
- `run_jvm.sh`: **3/3 PASS**

## 5. Cấu trúc thư mục

```text
.
├── lexer.l              # Flex: token, comment, số dòng, lỗi từ vựng
├── parser.y             # Bison: văn phạm, ưu tiên, phục hồi lỗi, sinh AST
├── ast.h / ast.c        # AST, in AST, bảng ký hiệu + kiểm tra ngữ nghĩa/kiểu
├── tac.h / tac.c        # TAC dạng Quadruple, scope TAC, bảng kiểu biến
├── jasmin.h / jasmin.c  # TAC -> Jasmin/JVM, local slot, operand stack
├── diag.h / diag.c      # mã lỗi, bảng ký hiệu, ghi tệp .log (JSON)
├── main.c               # điều phối, xử lý cờ dòng lệnh, tệp đầu ra
├── Makefile
├── run_tests.sh         # bộ kiểm thử CLI
├── run_jvm.sh           # kiểm thử chạy thật trên JVM
├── collect_results.sh   # sinh kết quả thực tế + artifacts mẫu
├── tests/
│   ├── *.upl            # 12 chương trình kiểm thử
│   ├── expected/*.out   # kết quả mong đợi trên JVM
│   └── actual/          # kết quả thực tế (sinh bởi collect_results.sh)
├── example/             # TAC mẫu, .j, .class, javap, kết quả chạy mẫu
└── docs/
    ├── REPORT.md        # báo cáo đầy đủ
    ├── REPORT.pdf       # bản PDF
    └── ...              # đề bài gốc
```

## 6. Báo cáo và mẫu nộp

- **Báo cáo:** `docs/REPORT.md` (bản PDF: `docs/REPORT.pdf`)
  - Kiến trúc compiler, bảng ký hiệu, quy tắc ngữ nghĩa
  - Biểu diễn TAC, dịch TAC → JVM, ánh xạ local slot, quản lý operand stack
  - Bộ kiểm thử, kết quả mong đợi/thực tế
- **Bộ kiểm thử:** `tests/*.upl`, `tests/expected/*.out`, `tests/actual/`
- **Mẫu TAC / .j / .class:**
  - `example/ex1_tac_output.txt`
  - `example/ex12_codegen.tac.txt`
  - `example/ex12_codegen.j`
  - `example/ex12_codegen.class`
  - `example/ex12_codegen.javap.txt`
  - `example/slot_demo.*` (minh họa local slot)

## 7. Ghi chú

Đồ án thực hiện đúng các yêu cầu bắt buộc (Req 1–3). Phần tối ưu hóa (bonus) không được triển khai; báo cáo có mục "Hạn chế và hướng phát triển".
