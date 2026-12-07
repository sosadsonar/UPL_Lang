# BÁO CÁO BÀI TẬP LỚN — TRÌNH BIÊN DỊCH NGÔN NGỮ UPL

**Nhóm 8**

| Họ tên | MSSV |
|---|---|
| Ngô Hoàng Nhật | 24021588 |
| Phạm Vân Anh | 22028099 |

**Môn học:** Nguyên lý ngôn ngữ lập trình / Chương trình dịch  
**Đề tài:** Xây dựng trình biên dịch cho ngôn ngữ UPL — sinh mã trung gian TAC và Java bytecode (Jasmin)

---

## Mục lục

1. [Tổng quan và cách chạy](#1-tổng-quan-và-cách-chạy)
2. [Kiến trúc trình biên dịch](#2-kiến-trúc-trình-biên-dịch)
3. [Bộ phân tích từ vựng và cú pháp](#3-bộ-phân-tích-từ-vựng-và-cú-pháp)
4. [Cây cú pháp trừu tượng (AST)](#4-cây-cú-pháp-trừu-tượng-ast)
5. [Bảng ký hiệu (Symbol Table)](#5-bảng-ký-hiệu-symbol-table)
6. [Các quy tắc ngữ nghĩa](#6-các-quy-tắc-ngữ-nghĩa)
7. [Biểu diễn mã trung gian TAC](#7-biểu-diễn-mã-trung-gian-tac)
8. [Dịch TAC sang lệnh JVM (Jasmin)](#8-dịch-tac-sang-lệnh-jvm-jasmin)
9. [Ánh xạ local slot](#9-ánh-xạ-local-slot)
10. [Quản lý ngăn xếp toán hạng](#10-quản-lý-ngăn-xếp-toán-hạng)
11. [Bộ kiểm thử và kết quả](#11-bộ-kiểm-thử-và-kết-quả)
12. [Mẫu TAC, tệp .j và .class](#12-mẫu-tac-tệp-j-và-class)
13. [Hạn chế và hướng phát triển](#13-hạn-chế-và-hướng-phát-triển)
14. [Phụ lục: cờ dòng lệnh và thông báo lỗi](#14-phụ-lục-cờ-dòng-lệnh-và-thông-báo-lỗi)

---

## 1. Tổng quan và cách chạy

### 1.1. Mục tiêu

Đồ án xây dựng một trình biên dịch hoàn chỉnh cho ngôn ngữ **UPL**:

- Phân tích từ vựng bằng **Flex** (`lexer.l`).
- Phân tích cú pháp bằng **Bison** (`parser.y`), sinh AST.
- Kiểm tra ngữ nghĩa và kiểu tĩnh (`ast.c`).
- Sinh mã trung gian **Three-Address Code** dạng bộ tứ (`tac.c`).
- Dịch TAC sang **Java bytecode** thông qua hợp ngữ **Jasmin** (`jasmin.c`).
- Biên dịch tệp `.j` bằng `jasmin` thành `.class` và chạy trên JVM.

### 1.2. Môi trường và cài đặt

Yêu cầu: Linux, `gcc`, `bison`, `flex`, Java Runtime Environment (JRE) và Jasmin.

```bash
sudo apt update
sudo apt install build-essential bison flex default-jdk jasmin-sable
```

Kiểm tra:

```bash
gcc --version
bison --version | head -1
flex --version
java -version
jasmin -version 2>/dev/null || echo "jasmin đã cài"
```

### 1.3. Biên dịch chương trình

```bash
cd upl_lang
make            # sinh parser.tab.c, lex.yy.c và chương trình ./upl
make clean      # xóa các tệp sinh tự động
```

### 1.4. Cách chạy

```bash
# 1) Kiểm tra cú pháp + ngữ nghĩa, in AST
./upl tests/ex1_valid.upl

# 2) In thêm mã trung gian TAC (dạng văn bản + bảng bộ tứ)
./upl --tac tests/ex1_valid.upl

# 3) Sinh Jasmin (.j) cho chương trình hợp lệ
./upl -j build/ex12_codegen.j tests/ex12_codegen.upl

# 4) Dịch .j -> .class và chạy trên JVM
jasmin -d build build/ex12_codegen.j
java -cp build ex12_codegen

# 5) Chạy toàn bộ bộ kiểm thử
./run_tests.sh -v          # 15 ca kiểm thử CLI
./run_jvm.sh               # 3 chương trình chạy thật trên JVM
./collect_results.sh       # sinh lại toàn bộ kết quả thực tế trong tests/actual/ và example/
```

Các cờ chính:

| Cờ | Ý nghĩa |
|---|---|
| `--tac` | In TAC sau khi phân tích (Req 2) |
| `-j <file.j>` / `--jasmin <file.j>` | Sinh mã Jasmin (Req 3) |
| `--class <Tên>` | Đặt tên lớp Java (mặc định lấy theo tên tệp `.j`) |
| `--no-sem` | Bỏ qua kiểm tra ngữ nghĩa |
| `--trace` | In vết phân tích cú pháp của Bison ra stderr |

### 1.5. Cấu trúc thư mục

```text
upl_lang/
├── lexer.l              # định nghĩa token (Flex)
├── parser.y             # văn phạm + hành động sinh AST (Bison)
├── ast.h / ast.c        # AST, in AST, kiểm tra ngữ nghĩa + kiểu
├── tac.h / tac.c        # sinh TAC dạng Quadruple, bảng kiểu biến
├── jasmin.h / jasmin.c  # dịch TAC -> Jasmin / JVM bytecode
├── main.c               # điều phối các giai đoạn, xử lý cờ dòng lệnh
├── Makefile
├── run_tests.sh         # bộ kiểm thử CLI
├── run_jvm.sh           # biên dịch + chạy các chương trình mẫu trên JVM
├── collect_results.sh   # sinh kết quả thực tế và artifacts mẫu
├── tests/
│   ├── *.upl            # 12 chương trình kiểm thử
│   ├── expected/*.out   # kết quả mong đợi khi chạy trên JVM
│   └── actual/          # kết quả thực tế (sinh bởi collect_results.sh)
├── example/             # TAC mẫu, .j, .class, javap, kết quả chạy mẫu
└── docs/
    ├── REPORT.md        # báo cáo này
    ├── REPORT.pdf       # bản PDF
    └── ...              # đề bài gốc
```

---

## 2. Kiến trúc trình biên dịch

### 2.1. Sơ đồ pipeline

```text
        Tệp nguồn .upl
              │
              ▼
   ┌─────────────────────┐
   │  lexer.l  (Flex)    │  token + số dòng + lexeme
   └─────────────────────┘
              │  token
              ▼
   ┌─────────────────────┐
   │  parser.y (Bison)   │  văn phạm LALR(1), phục hồi lỗi
   │  hành động mk_*()   │
   └─────────────────────┘
              │  con trỏ Node*
              ▼
   ┌─────────────────────┐
   │  ast.c              │  in AST, semantic_check()
   │  Scope / Sym        │  khai báo trước khi dùng + kiểm tra kiểu
   └─────────────────────┘
              │  AST hợp lệ
              ▼
   ┌─────────────────────┐
   │  tac.c              │  duyệt AST -> danh sách Quad
   │  TacScope/TacVarInfo│  đổi tên theo scope, sinh temp/nhãn
   └─────────────────────┘
              │  danh sách Quadruple
              ▼
   ┌─────────────────────┐
   │  jasmin.c           │  chọn lệnh JVM, cấp slot local
   │  Local[]            │  quản lý ngăn xếp toán hạng
   └─────────────────────┘
              │  tệp .j (Jasmin)
              ▼
   ┌─────────────────────┐
   │  jasmin + JVM       │
   └─────────────────────┘
              │
              ▼
        .class chạy được
```

### 2.2. Vai trò từng tệp

| Tệp | Vai trò |
|---|---|
| `lexer.l` | Nhận diện token, bỏ comment, đếm dòng, báo lỗi từ vựng |
| `parser.y` | Văn phạm phi ngữ cảnh, ưu tiên toán tử, phục hồi lỗi, gọi `mk_*` |
| `ast.h` | Định nghĩa `NodeKind`, `Node`, `VarType`, khai báo API |
| `ast.c` | Tạo nút, nối danh sách, in cây, `semantic_check` |
| `tac.h` | Định nghĩa `Quad`, `TacVarInfo`, API sinh TAC |
| `tac.c` | Sinh TAC, quản lý scope TAC, bảng kiểu biến nội bộ |
| `jasmin.h` | API `generate_jasmin` |
| `jasmin.c` | Dịch từng Quad sang Jasmin, cấp phát slot, sinh prologue |
| `main.c` | Đọc cờ, gọi các giai đoạn, in kết quả, trả mã thoát |

### 2.3. Xử lý lỗi và mã thoát

- Lỗi từ vựng: in ra `stderr`, tăng `lex_errors`.
- Lỗi cú pháp: `yyerror` in dòng và thông điệp, tăng `syntax_errors`.
- Lỗi ngữ nghĩa/kiểu: `sem_err` in ra `stderr`, tăng `sem_errors`.
- Nếu có bất kỳ lỗi nào: **không** in AST đầy đủ, **không** sinh TAC/Jasmin.
- Mã thoát: `0` nếu hợp lệ, `1` nếu có lỗi, `2` nếu không mở được tệp.

---

## 3. Bộ phân tích từ vựng và cú pháp

### 3.1. Token

Các nhóm token chính trong `lexer.l`:

| Nhóm | Mẫu | Token |
|---|---|---|
| Từ khóa | `begin end int bool float double char string if then else do while for print true false` | `BEGIN_KW`, ... |
| Định danh | `[a-zA-Z]+[0-9]*` | `ID` (lexeme) |
| Số nguyên | `[0-9]+` | `NUM` (giá trị) |
| Số thực | `REAL` (`1.5`, `25e-3`, ...) | `DOUBLE_LIT` |
| Số thực float | `REAL[fF]` | `FLOAT_LIT` |
| Ký tự | `'a'`, `'\n'`, `'\''` | `CHAR_LIT` |
| Chuỗi | `"..."` có escape | `STRING_LIT` |
| So sánh | `> >= < <= == !=` | `>` `GE` ... |
| Dịch bit | `<< >> <<= >>=` | `SHL`, `SHR`, `SHL_ASSIGN`, `SHR_ASSIGN` |
| Số học | `+ - * / % **` | `'+'` ... `POW` |
| Logic/bit | `&& \|\| ! & \| ^` | `AND`, `OR`, `'!'`, ... |
| Câu lệnh | `; ( ) { }` | ký tự tương ứng |

Lexer còn phát hiện:

- Định danh sai quy tắc (chữ số không ở cuối), ví dụ `a1b`.
- Số thực thiếu phần thập phân, ví dụ `3.`.
- Chuỗi/ký tự không đóng.
- Comment `/*` không có `*/`.
- Ký tự không hợp lệ.

Mỗi token được gắn `yylloc.first_line = yylloc.last_line = line_num` để AST và thông báo lỗi có số dòng.

### 3.2. Văn phạm và ưu tiên

`parser.y` dùng văn phạm tương đương với đặc tả trong đề. Bảng ưu tiên từ thấp đến cao:

| Mức | Toán tử | Kết hợp |
|---|---|---|
| 1 | `if ... then ...` không `else` (`LOWER_THAN_ELSE`) | — |
| 2 | `else` | — |
| 3 | `\|\|` | trái |
| 4 | `&&` | trái |
| 5 | `\|` | trái |
| 6 | `^` | trái |
| 7 | `&` | trái |
| 8 | `== != < > <= >=` | không kết hợp |
| 9 | `<< >>` | trái |
| 10 | `+ -` | trái |
| 11 | `* / %` | trái |
| 12 | `**` | phải |
| 13 | `!` và `-` một ngôi (`UMINUS`) | phải |

Nhờ `%nonassoc LOWER_THAN_ELSE` đứng trước `%nonassoc ELSE`, **dangling-else** được giải quyết đúng: `else` gắn với `if` gần nhất. Ví dụ `tests/ex1_valid.upl` dòng 10:

```upl
if (x == 1) then if (a) then x = 0; else x = 5;
```

AST in ra cho thấy `else` thuộc `if (a)` bên trong.

### 3.3. Phục hồi lỗi cú pháp

Các luật phục hồi trong `parser.y`:

```bison
stmt
    : ... 
    | error ';'   { $$ = NULL; yyerrok; }   /* bỏ đến ; rồi tiếp tục */
    | error       { $$ = NULL; }             /* dừng ở đầu câu lệnh khác, } hoặc end */
    ;

paren_expr
    : '(' expr ')'
    | '(' error ')' { $$ = NULL; yyerrok; }
    ;

for_stmt
    : FOR '(' init_for ';' opt_expr ';' opt_assign ')' stmt
    | FOR '(' error ')' stmt { $$ = NULL; free_ast($5); yyerrok; }
    ;
```

Nhờ đó một lần chạy có thể báo **nhiều lỗi ở nhiều dòng** (xem `tests/ex2_syntax_errors.upl`: 7 lỗi cú pháp).

---

## 4. Cây cú pháp trừu tượng (AST)

### 4.1. Cấu trúc nút

```c
typedef enum {
    N_PROGRAM, N_BLOCK, N_DECL, N_ASSIGN, N_IF, N_DOWHILE, N_FOR, N_PRINT,
    N_BINOP, N_UNOP, N_ID, N_NUM, N_BOOL, N_REAL, N_CHAR, N_STR
} NodeKind;

typedef struct Node {
    NodeKind kind;
    int line;
    char *str;          /* tên biến / literal bool / lexeme */
    const char *op;     /* toán tử */
    int num;            /* giá trị số, hoặc kiểu của Decl */
    struct Node *c[4];  /* các con */
    struct Node *next;  /* câu lệnh kế tiếp trong danh sách */
} Node;
```

Danh sách câu lệnh được nối bằng `next`; `c[0..3]` biểu diễn các thành phần:

| Nút | `c[0]` | `c[1]` | `c[2]` | `c[3]` |
|---|---|---|---|---|
| `N_PROGRAM`, `N_BLOCK` | danh sách câu lệnh | — | — | — |
| `N_DECL` | biểu thức khởi tạo | — | — | — |
| `N_ASSIGN` | vế phải | — | — | — |
| `N_IF` | điều kiện | nhánh then | nhánh else (nếu có) | — |
| `N_DOWHILE` | thân | điều kiện | — | — |
| `N_FOR` | init | cond | update | body |
| `N_PRINT` | biểu thức | — | — | — |
| `N_BINOP` | trái | phải | — | — |
| `N_UNOP` | toán hạng | — | — | — |

Ví dụ AST của `y = x * 2 + 1;`:

```text
Assign y =  (dòng 1)
└── value: BinOp +
    ├── BinOp *
    │   ├── Id x
    │   └── Num 2
    └── Num 1
```

`*` nằm sâu hơn `+` vì có độ ưu tiên cao hơn.

### 4.2. Hàm tạo nút

`ast.c` cung cấp `mk_program`, `mk_block`, `mk_decl`, `mk_assign`, `mk_if`, `mk_dowhile`, `mk_for`, `mk_print`, `mk_binop`, `mk_unop`, `mk_id`, `mk_num`, `mk_bool`, `mk_real`, `mk_char`, `mk_str`. Mỗi hàm cấp phát `Node`, gán `kind`, `line` và các con tương ứng.

Các hành động trong `parser.y` là **SDT dạng hậu tố**: chạy ngay khi parser rút gọn sản phẩm, nên chỉ dùng thuộc tính tổng hợp — tương ứng SDD S-attributed trong đề.

---

## 5. Bảng ký hiệu (Symbol Table)

Trình biên dịch dùng **ba bảng ký hiệu khác nhau** ở ba giai đoạn, mỗi bảng phục vụ một mục đích.

### 5.1. Bảng ký hiệu ngữ nghĩa (`ast.c`)

```c
typedef struct Sym  { char *name; int type; struct Sym *next; } Sym;
typedef struct Scope { Sym *syms; struct Scope *up; } Scope;
```

- `Scope` là một **ngăn xếp phạm vi** liên kết qua `up`.
- Mỗi khối `{ ... }`, mỗi nhánh `if`/`else`, mỗi thân `do`/`for` mở một `Scope` mới (`push_scope`).
- `declare`: thêm biến vào phạm vi trong cùng; nếu trùng tên trong **cùng phạm vi** → lỗi.
- `lookup`: tìm từ phạm vi trong ra ngoài, cho phép **che khuất** (shadowing) hợp lệ.
- `pop_scope`: giải phóng phạm vi khi ra khỏi khối.

Các thao tác:

| Hàm | Ý nghĩa |
|---|---|
| `push_scope()` | Mở phạm vi mới |
| `pop_scope()` | Đóng phạm vi hiện tại |
| `find_in(scope, name)` | Tìm trong đúng một phạm vi |
| `lookup(name)` | Tìm từ trong ra ngoài |
| `sem_err(kind, line, ...)` | In lỗi, tăng `sem_errors` |

### 5.2. Bảng ký hiệu TAC (`tac.c`)

Khi sinh TAC, cấu trúc khối lồng nhau bị làm phẳng. Nếu giữ nguyên tên biến sẽ xảy ra xung đột, nên TAC dùng bảng riêng:

```c
typedef struct TacSym {
    char *orig_name;      /* tên gốc, vd: x */
    char *internal_name;  /* tên nội bộ, vd: x_0, x_2 */
    int type;
    struct TacSym *next;
} TacSym;

typedef struct TacScope {
    int scope_id;
    TacSym *syms;
    struct TacScope *up;
} TacScope;
```

Quy tắc đổi tên:

- Mỗi phạm vi có `scope_id` tăng dần: chương trình = 0, mỗi khối/nhánh/thân vòng lặp tiếp theo tăng 1.
- Biến nguồn `x` khai báo ở phạm vi `k` → tên nội bộ `x_k`.
- Biến tạm sinh tự động: `t0`, `t1`, ... qua `new_temp(type)`.
- Nhãn sinh tự động: `L0`, `L1`, ... qua `new_label()`.

Ví dụ `tests/ex12_codegen.upl`:

```upl
int x = 7;
{
    int x = 100;   // che biến ngoài
    print(x);
}
print(x);
```

TAC sinh ra `x_0` cho biến ngoài và `x_1` cho biến trong khối, nhờ đó hai biến không xung đột.

### 5.3. Bảng kiểu biến TAC (`TacVarInfo`)

TAC không mang khai báo kiểu. Vì vậy `tac.c` duy trì song song:

```c
typedef struct TacVarInfo {
    char *name;   /* x_0, t0, ... */
    int type;     /* T_INT, T_BOOL, T_FLOAT, T_DOUBLE, T_CHAR, T_STRING */
    struct TacVarInfo *next;
} TacVarInfo;
```

- `register_var_type(name, type)` được gọi khi khai báo biến và khi tạo temp.
- `tac_get_var_type(name)` cho phép `jasmin.c` chọn đúng lệnh JVM.
- `tac_get_var_table()` trả về toàn bộ bảng để cấp phát local slot.

### 5.4. Bảng local JVM (`jasmin.c`)

```c
typedef struct { char *name; int type; int index; } Local;
static Local *locals;
static int n_locals, next_index;
```

Bảng này là kết quả ánh xạ từ `TacVarInfo` sang chỉ số slot, trình bày chi tiết ở mục 9.

---

## 6. Các quy tắc ngữ nghĩa

### 6.1. Quy tắc khai báo

| Quy tắc | Cách kiểm tra | Thông báo |
|---|---|---|
| Biến phải khai báo trước khi dùng | `type_of(N_ID)` gọi `lookup` | `biến 'x' được dùng khi chưa khai báo` |
| Biến phải khai báo trước khi gán | `check_stmt(N_ASSIGN)` gọi `lookup` | `biến 'x' được gán khi chưa khai báo` |
| Không khai báo trùng trong cùng phạm vi | `find_in(cur, name)` | `biến 'x' đã được khai báo trong phạm vi này` |
| Khởi tạo được kiểm tra **trước** khi khai báo | `type_of(init)` trước `declare` | `int x = x + 1;` báo lỗi `x` chưa khai báo |
| Che khuất ở phạm vi trong được phép | `lookup` từ trong ra ngoài | — |

### 6.2. Hệ thống kiểu

Các kiểu: `int`, `bool`, `float`, `double`, `char`, `string`.

Quy ước:

- `char` được dùng như số nguyên trong ngữ cảnh số học (`is_intl` = `int` hoặc `char`).
- Thứ tự nới rộng: `int < float < double`.
- `arith_type(a, b)` trả về kiểu rộng hơn; `char` được nâng thành `int`.

### 6.3. Luật kiểu của toán tử

| Toán tử | Kiểu toán hạng yêu cầu | Kiểu kết quả |
|---|---|---|
| `+` | số với số | `widen(a, b)` |
| `+` | `string` với `string` | `string` (nối chuỗi) |
| `- * / **` | số với số | `widen(a, b)` |
| `%` | `int`/`char` với `int`/`char` | `int` |
| `<< >>` | `int`/`char` với `int`/`char` | `int` |
| `& \| ^` | `bool` với `bool` | `bool` |
| `& \| ^` | `int`/`char` với `int`/`char` | `int` |
| `== !=` | cùng kiểu, hoặc cả hai là số | `bool` |
| `< > <= >=` | cả hai là số, hoặc `string` với `string` | `bool` |
| `&& \|\|` | `bool` với `bool` | `bool` |
| `!` | `bool` | `bool` |
| `-` một ngôi | số | cùng kiểu (`char` → `int`) |

### 6.4. Quy tắc gán `assignable(dst, src)`

| `dst` | Nhận được từ |
|---|---|
| `int` | `int`, `char` |
| `float` | `float`, `int`, `char` |
| `double` | `double`, `float`, `int`, `char` |
| `bool` | chỉ `bool` |
| `char` | chỉ `char` |
| `string` | chỉ `string` |

Ví dụ sai: `int i = 1.5;` → `không thể gán giá trị kiểu double cho biến 'i'`.

### 6.5. Điều kiện và gán kết hợp

- Điều kiện của `if`, `do-while`, phần `cond` của `for` phải là `bool`:
  ```text
  Lỗi kiểu (dòng 11): điều kiện của if phải là bool, nhận được int
  ```
- `<<=` và `>>=` chỉ dùng cho `int`/`char`; cả biến đích và vế phải phải là `int`/`char`.
- `print(e)` chấp nhận mọi kiểu; kiểu của `e` được lưu vào `Quad.result_type` để chọn `println` đúng.

### 6.6. Ví dụ kiểm tra ngữ nghĩa

`tests/ex10_type_errors.upl` tạo **14 lỗi**:

```text
Lỗi kiểu (dòng 2): không thể gán giá trị kiểu double cho biến 'i'
Lỗi ngữ nghĩa (dòng 12): biến 'chuakhaibao' được gán khi chưa khai báo
Lỗi kiểu (dòng 13): toán tử '<<=' chỉ dùng cho int/char (biến 'f')
Lỗi kiểu (dòng 14): toán tử '%' không áp dụng được cho các kiểu (double, int)
...
Kết quả: 0 lỗi từ vựng, 0 lỗi cú pháp, 14 lỗi ngữ nghĩa/kiểu.
```

`tests/ex11_types_semantic_ok.upl` kiểm tra các trường hợp hợp lệ: nới rộng `int → float → double`, `char` trong số học, nối chuỗi, so sánh chuỗi, biểu thức bool lồng nhau.

---

## 7. Biểu diễn mã trung gian TAC

### 7.1. Cấu trúc Quadruple

```c
typedef struct Quad {
    char *op;           /* mã lệnh / toán tử */
    char *arg1;         /* toán hạng 1 */
    char *arg2;         /* toán hạng 2 (NULL nếu không có) */
    char *result;       /* biến đích hoặc nhãn đích */
    int result_type;    /* kiểu của result (T_INT, T_BOOL, ...) */
    struct Quad *next;
} Quad;
```

TAC được lưu dưới dạng **danh sách liên kết** các bộ tứ, đúng thứ tự thực thi.

### 7.2. Tập lệnh TAC

| Nhóm | Bộ tứ `(op, arg1, arg2, result)` | Dạng văn bản | Ví dụ |
|---|---|---|---|
| Gán | `("=", arg1, NULL, result)` | `result = arg1` | `x_0 = 10` |
| Hai ngôi | `(op, arg1, arg2, result)` | `result = arg1 op arg2` | `t0 = a_0 + b_0` |
| Một ngôi | `(op, arg1, NULL, result)` | `result = op arg1` | `t1 = - x_0`, `t2 = ! a_0` |
| Gán dịch bit | `("<<", target, rhs, tmp)` + `("=", tmp, NULL, target)` | `tmp = target << rhs` / `target = tmp` | `x_0 <<= 2` |
| Nhãn | `("label", NULL, NULL, L)` | `L:` | `L0:` |
| Nhảy | `("goto", NULL, NULL, L)` | `goto L` | `goto L1` |
| Nhảy nếu sai | `("ifFalse", cond, NULL, L)` | `ifFalse cond goto L` | `ifFalse t3 goto L1` |
| Nhảy nếu đúng | `("if", cond, NULL, L)` | `if cond goto L` | `if t3 goto L0` |
| In | `("print", arg1, NULL, NULL)` | `print arg1` | `print x_0` |

Các toán tử hai ngôi được hỗ trợ: `+ - * / % ** << >> & | ^ && || == != < > <= >=`.

`result_type` giữ kiểu của kết quả (hoặc kiểu của biểu thức cần in với lệnh `print`). Với các lệnh không trả về giá trị (`label`, `goto`, `if`, `ifFalse`), `result_type = T_ERR`.

### 7.3. Sinh TAC cho cấu trúc điều khiển

**if không else:**

```text
<cond -> t>
ifFalse t goto L_end
<khối then>
L_end:
```

**if có else:**

```text
<cond -> t>
ifFalse t goto L_else
<khối then>
goto L_end
L_else:
<khối else>
L_end:
```

**do-while:**

```text
L_start:
<thân>
<cond -> t>
if t goto L_start
```

**for:**

```text
<init>
L_cond:
<cond -> t>              (nếu có)
ifFalse t goto L_end
<thân>
<update>
goto L_cond
L_end:
```

Trong mã nguồn, các khuôn mẫu này nằm ở `gen_stmt` trong `tac.c`.

### 7.4. Sinh biểu thức

`gen_expr` duyệt AST theo thứ tự sau:

- `N_ID` → tra `TacSym`, trả về tên nội bộ.
- `N_NUM` → chuỗi số.
- `N_BOOL` → `1` / `0`.
- `N_REAL`, `N_CHAR`, `N_STR` → giữ lexeme.
- `N_UNOP` → sinh temp, emit `(op, value, NULL, temp)`.
- `N_BINOP` → sinh TAC cho trái, phải, sinh temp, emit `(op, left, right, temp)`.

Kiểu của temp được suy bằng `infer_expr_type`, đồng bộ với luật kiểu ở `ast.c`.

### 7.5. Ví dụ TAC

Với chương trình:

```upl
begin
    int x = 1;
    int y = x + 2 * 3;
    bool a = x >= y;
    print(y);
end
```

TAC sinh ra:

```text
    x_0 = 1
    t0 = 2 * 3
    t1 = x_0 + t0
    y_0 = t1
    t2 = x_0 >= y_0
    a_0 = t2
    print y_0
```

Dạng bảng bộ tứ (trích từ `--tac`):

```text
Idx   | Op       | Arg1       | Arg2       | Result     | Type
------------------------------------------------------------------
0     | =        | 1          | -          | x_0        | int
1     | *        | 2          | 3          | t0         | int
2     | +        | x_0        | t0         | t1         | int
...
```

---

## 8. Dịch TAC sang lệnh JVM (Jasmin)

### 8.1. Phân lớp kiểu

`jasmin.c` gom kiểu UPL thành bốn "lớp" JVM:

| Lớp | Kiểu UPL | Load/Store | Số slot |
|---|---|---|---|
| `I` | `int`, `bool`, `char` | `iload` / `istore` | 1 |
| `F` | `float` | `fload` / `fstore` | 1 |
| `D` | `double` | `dload` / `dstore` | 2 |
| `A` | `string` | `aload` / `astore` | 1 |

Descriptor cho `println`:

| Kiểu | Descriptor |
|---|---|
| `int` | `I` |
| `bool` | `Z` |
| `char` | `C` |
| `float` | `F` |
| `double` | `D` |
| `string` | `Ljava/lang/String;` |

### 8.2. Bảng dịch lệnh

| TAC | Jasmin / JVM |
|---|---|
| `x = 5` | `iconst_5` (hoặc `bipush`/`sipush`/`ldc`) + `istore slot(x)` |
| `x = 2.5` | `ldc2_w 2.5` + `dstore slot(x)` |
| `t = a + b` (int) | `iload a` / `iload b` / `iadd` / `istore t` |
| `t = a + b` (float/double) | `fload`/`dload` + `fadd`/`dadd` |
| `t = a - b` | `isub` / `fsub` / `dsub` |
| `t = a * b` | `imul` / `fmul` / `dmul` |
| `t = a / b` | `idiv` / `fdiv` / `ddiv` |
| `t = a % b` | `irem` / `frem` / `drem` |
| `t = a ** b` | `Math.pow(DD)D` + ép kiểu về kiểu kết quả |
| `t = a << b` | `ishl` |
| `t = a >> b` | `ishr` |
| `t = a & b` | `iand` |
| `t = a \| b` | `ior` |
| `t = a ^ b` | `ixor` |
| `t = a && b` | `iand` (bool biểu diễn 0/1) |
| `t = a \|\| b` | `ior` (bool biểu diễn 0/1) |
| `t = -a` | `ineg` / `fneg` / `dneg` |
| `t = !a` | `iconst_1` + `ixor` |
| `print x` | `getstatic System.out` + load + `println(desc)` |

### 8.3. So sánh

Với số nguyên:

```text
iload a
iload b
if_icmplt CMP0_T
iconst_0
goto CMP0_E
CMP0_T:
iconst_1
CMP0_E:
istore t
```

Với `float`/`double`, dùng `fcmpg/fcmpl` hoặc `dcmpg/dcmpl` rồi `iflt/ifgt/...`. Việc chọn `g`/`l` đảm bảo NaN cho kết quả sai như Java.

Với `string`:

- `==` → `String.equals(Object)Z`.
- `!=` → `String.equals` + `iconst_1` + `ixor`.

### 8.4. Nối chuỗi

TAC `t = a + b` với `result_type = string` được dịch thành:

```text
new java/lang/StringBuilder
dup
invokespecial java/lang/StringBuilder/<init>()V
<load a>
invokevirtual java/lang/StringBuilder/append(...)Ljava/lang/StringBuilder;
<load b>
invokevirtual java/lang/StringBuilder/append(...)Ljava/lang/StringBuilder;
invokevirtual java/lang/StringBuilder/toString()Ljava/lang/String;
astore t
```

### 8.5. Ép kiểu

Khi toán hạng có kiểu khác kiểu đích, `emit_conv` phát lệnh:

| Từ → Đến | Lệnh |
|---|---|
| int → float | `i2f` |
| int → double | `i2d` |
| float → double | `f2d` |
| double → float | `d2f` |
| float → int | `f2i` |
| double → int | `d2i` |

### 8.6. Khung lớp Java

Mỗi chương trình UPL sinh một lớp công khai với:

```jasmin
.class public <TênLớp>
.super java/lang/Object

.method public <init>()V
    aload_0
    invokespecial java/lang/Object/<init>()V
    return
.end method

.method public static main([Ljava/lang/String;)V
    .limit stack 16
    .limit locals <N>
    ...
    return
.end method
```

Tên lớp lấy từ tên tệp `.j` (hoặc `--class`).

### 8.7. Khởi tạo local mặc định

Để JVM verifier không báo lỗi khi biến được khai báo nhưng không khởi tạo, prologue khởi tạo **mọi** local:

| Kiểu | Giá trị mặc định | Lệnh |
|---|---|---|
| `int`, `bool`, `char` | 0 | `iconst_0` + `istore` |
| `float` | 0.0 | `fconst_0` + `fstore` |
| `double` | 0.0 | `dconst_0` + `dstore` |
| `string` | `""` | `ldc ""` + `astore` |

---

## 9. Ánh xạ local slot

### 9.1. Thuật toán

Trong `jasmin.c`, hàm `build_locals()`:

1. Đếm số phần tử của `TacVarInfo`.
2. Duyệt bảng theo **thứ tự khai báo** (bảng được chèn đầu, nên duyệt ngược).
3. Slot 0 dành cho tham số `String[] args` của `main`.
4. `next_index` bắt đầu từ 1.
5. Với mỗi biến:
   - `slot = next_index`.
   - `next_index += slots(type)`, trong đó `slots = 2` nếu `double`, ngược lại `1`.
6. `.limit locals` = `next_index`.

Mã giả:

```text
next_index = 1
for each var in declaration_order:
    local[var].index = next_index
    next_index += (type == double ? 2 : 1)
.limit locals next_index
```

### 9.2. Ví dụ

Chương trình `example/slot_demo.upl`:

```upl
begin
    int    a = 10;
    double d = 2.5;
    char   c = 'A';
    bool   f = true;
    string s = "hi";
    ...
end
```

Bảng slot:

| Biến TAC | Kiểu | Slot | Số slot |
|---|---|---|---|
| `args` | `String[]` | 0 | 1 |
| `a_0` | int | 1 | 1 |
| `d_0` | double | 2 | 2 (slot 2 và 3) |
| `c_0` | char | 4 | 1 |
| `f_0` | bool | 5 | 1 |
| `s_0` | string | 6 | 1 |

Do đó `.limit locals 7`. Trích `example/slot_demo.j`:

```jasmin
.method public static main([Ljava/lang/String;)V
    .limit stack 16
    .limit locals 7

    ; --- khởi tạo giá trị mặc định cho các biến ---
    iconst_0
    istore 1    ; a_0 : int
    dconst_0
    dstore 2    ; d_0 : double
    iconst_0
    istore 4    ; c_0 : char
    iconst_0
    istore 5    ; f_0 : bool
    ldc ""
    astore 6    ; s_0 : string
```

Chú ý: `d_0` chiếm slot 2 và 3, nên biến kế tiếp `c_0` bắt đầu ở slot 4.

### 9.3. Nhận xét

- Cách cấp phát này đơn giản, đúng và ổn định vì TAC đã làm phẳng mọi scope; mỗi tên nội bộ là duy nhất.
- Biến tạm cũng được cấp slot riêng. Với chương trình lớn, số local tăng theo số temp; có thể tối ưu bằng tái sử dụng slot theo liveness (ngoài phạm vi đồ án).
- `double` chiếm 2 slot theo đúng đặc tả JVM.

---

## 10. Quản lý ngăn xếp toán hạng

### 10.1. Nguyên tắc

JVM là máy ngăn xếp: mỗi lệnh đẩy/pop toán hạng. Bộ sinh mã dịch **từng Quad độc lập** theo khuôn mẫu:

```text
<đẩy toán hạng 1>
<đẩy toán hạng 2>
<lệnh toán tử>        ; pop 2, push 1
<store kết quả>       ; pop 1
```

Sau mỗi Quad, độ sâu ngăn xếp trở về 0. Nhờ đó:

- Các nhãn (`label`) luôn là điểm ngăn xếp rỗng.
- Nhảy có điều kiện/không điều kiện không mang giá trị trên stack.
- Có thể nối các basic block an toàn.

### 10.2. Độ sâu tối đa

| Quad | Chuỗi lệnh | Độ sâu tối đa |
|---|---|---|
| Gán | load (1) → store (0) | 1 |
| Hai ngôi | load (1) → load (2) → op (1) → store (0) | 2 |
| So sánh | load (1) → load (2) → cmp (1) → nhánh | 2 |
| `print` | `getstatic` (1) → load (2) → `println` (0) | 2 |
| Nối chuỗi | `new` (1) → `dup` (2) → `<init>` (1) → load (2) → `append` (1) ... → `store` (0) | 2 |
| Nhảy | load (1) → `ifXX` (0) | 1 |

Vì vậy `.limit stack 16` là **dư an toàn**. Có thể tính chính xác max stack bằng một pass phân tích, nhưng với TAC phẳng hiện tại, cận 2 là đủ; 16 giúp tránh lỗi verifier khi mở rộng mã.

### 10.3. Ví dụ: so sánh

TAC:

```text
t3 = i_1 < 10
ifFalse t3 goto L1
```

Jasmin:

```jasmin
    iload 7              ; i_1
    bipush 10
    if_icmplt CMP0_T
    iconst_0
    goto CMP0_E
CMP0_T:
    iconst_1
CMP0_E:
    istore 9             ; t3
    ...
    iload 9
    ifeq L1
```

Ngăn xếp:

1. `iload` → [i]
2. `bipush` → [i, 10]
3. `if_icmplt` pop 2 → []
4. `iconst_0`/`iconst_1` → [0/1]
5. `istore` pop 1 → []
6. `iload t3` → [t3]
7. `ifeq` pop 1 → []

### 10.4. Ví dụ: nối chuỗi

Với `s = s + "cd"`:

```jasmin
    new java/lang/StringBuilder
    dup
    invokespecial java/lang/StringBuilder/<init>()V
    aload 6
    invokevirtual java/lang/StringBuilder/append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    ldc "cd"
    invokevirtual java/lang/StringBuilder/append(Ljava/lang/String;)Ljava/lang/StringBuilder;
    invokevirtual java/lang/StringBuilder/toString()Ljava/lang/String;
    astore 6
```

Mỗi `append` pop đối tượng StringBuilder và giá trị, rồi đẩy lại StringBuilder; cuối cùng `toString` đẩy String và `astore` lưu.

### 10.5. Ví dụ: in

```jasmin
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 1
    invokevirtual java/io/PrintStream/println(I)V
```

`getstatic` đẩy `PrintStream`, `iload` đẩy giá trị, `println` pop cả hai. Descriptor `(I)V` được chọn theo `result_type` của Quad `print`.

---

## 11. Bộ kiểm thử và kết quả

### 11.1. Cách chạy

```bash
./run_tests.sh              # tổng quan PASS/FAIL
./run_tests.sh -v           # in đầy đủ lệnh, log, mã thoát, điều kiện
./run_tests.sh -v -s        # kèm mã nguồn UPL có số dòng
./run_tests.sh -v ex2       # chỉ chạy test có tên chứa "ex2"
./run_jvm.sh                # biên dịch .j -> .class và chạy 3 chương trình
```

Mỗi ca trong `run_tests.sh` kiểm tra:

1. **Mã thoát** đúng mong đợi (`0` hợp lệ, `1` có lỗi).
2. **Chuỗi kết quả** bắt buộc xuất hiện trong stdout/stderr.

### 11.2. Danh sách ca kiểm thử

| # | Tệp | Nội dung | Mong đợi | Thực tế | KQ |
|---|---|---|---|---|---|
| 1 | `ex1_valid.upl` | Chương trình hợp lệ tổng hợp: if/else lồng, for, do-while, `**`, `<<=` | exit 0, in AST, `chương trình hợp lệ` | exit 0, AST đầy đủ, `Kết quả: chương trình hợp lệ.` | PASS |
| 2 | `ex2_syntax_errors.upl` | Nhiều lỗi cú pháp trên nhiều dòng | exit 1, `7 lỗi cú pháp` | 0 lỗi từ vựng, 7 lỗi cú pháp | PASS |
| 3 | `ex3_lex_errors.upl` | Lỗi từ vựng (`a1b`, `#`) | exit 1, `2 lỗi từ vựng` | 2 lỗi từ vựng, 1 lỗi cú pháp | PASS |
| 4 | `ex4_missing_end.upl` | Thiếu `end` | exit 1, `1 lỗi cú pháp` | `unexpected end of file`, 1 lỗi | PASS |
| 5 | `ex5_semantic.upl` | Khai báo trùng, dùng biến ngoài phạm vi, gán biến chưa khai báo | exit 1, `3 lỗi ngữ nghĩa` | 3 lỗi ngữ nghĩa | PASS |
| 6 | `ex6_recovery_brace.upl` | Phục hồi lỗi trong ngoặc/khối, thiếu `;` | exit 1, `3 lỗi cú pháp` | 3 lỗi cú pháp | PASS |
| 7 | `de_bai.upl` | Chương trình mẫu trong đề: có lỗi dùng biến trước khai báo và khai báo trùng | exit 1, `7 lỗi ngữ nghĩa/kiểu` | 7 lỗi ngữ nghĩa/kiểu | PASS |
| 8 | `ex7_types_valid.upl` | Hợp lệ với đủ 6 kiểu, escape, nới rộng, nối chuỗi | exit 0, `chương trình hợp lệ` | exit 0, hợp lệ | PASS |
| 9 | `ex8_types_lex_errors.upl` | Lỗi từ vựng: `'ab'`, `''`, chuỗi chưa đóng, `3.` | exit 1, `4 lỗi từ vựng` | 4 lỗi từ vựng (kèm 1 lỗi cú pháp) | PASS |
| 10 | `ex9_types_syntax_errors.upl` | Lỗi cú pháp trong khai báo/biểu thức | exit 1, `6 lỗi cú pháp` | 6 lỗi cú pháp | PASS |
| 11 | `ex10_type_errors.upl` | 14 lỗi kiểu/ngữ nghĩa có chủ đích | exit 1, `14 lỗi ngữ nghĩa/kiểu` | 14 lỗi | PASS |
| 12 | `ex11_types_semantic_ok.upl` | Các phép kiểu hợp lệ (nới rộng, char, string, bool) | exit 0, `chương trình hợp lệ` | exit 0, hợp lệ | PASS |
| 13 | `ex1_valid.upl` + `--tac` | Sinh TAC cho chương trình hợp lệ | exit 0, có `QUADRUPLES TABLE` | Có TAC văn bản + bảng bộ tứ | PASS |
| 14 | `ex7_types_valid.upl` + `--tac` | TAC với đủ kiểu | exit 0, có `QUADRUPLES TABLE` | Có TAC + bảng | PASS |
| 15 | `ex12_codegen.upl` + `-j` | Sinh Jasmin cho chương trình đủ cấu trúc | exit 0, `Đã sinh Jasmin` | sinh `build/t.j` thành công | PASS |

**Tổng hợp CLI:** 15/15 PASS.

### 11.3. Kiểm thử chạy thật trên JVM

`run_jvm.sh` biên dịch `.j` bằng `jasmin`, chạy `java`, rồi `diff` với `tests/expected/<tên>.out`.

| Chương trình | Kết quả mong đợi | Kết quả thực tế | Kết luận |
|---|---|---|---|
| `ex1_valid` | `tests/expected/ex1_valid.out` (2 dòng) | Khớp từng byte | PASS |
| `ex7_types_valid` | `tests/expected/ex7_types_valid.out` (8 dòng) | Khớp từng byte | PASS |
| `ex12_codegen` | `tests/expected/ex12_codegen.out` (27 dòng) | Khớp từng byte | PASS |

**Tổng hợp JVM:** 3/3 PASS.

Ví dụ output `ex1_valid`:

```text
7
503316494
```

Ví dụ output `ex12_codegen`:

```text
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

### 11.4. Kết quả thực tế lưu ở đâu

`./collect_results.sh` sinh:

- `tests/actual/cli/*.out`: stdout + stderr của từng ca CLI.
- `tests/actual/jvm/*.out`: output chương trình Java.
- `tests/actual/jvm/*.compile.log`, `*.jasmin.log`: log biên dịch.
- `tests/actual/run_tests_verbose.txt`: log đầy đủ `run_tests.sh -v`.
- `tests/actual/jvm/run_jvm_verbose.txt`: log `run_jvm.sh`.
- `tests/actual/SUMMARY.txt`: bảng PASS/FAIL tổng hợp.

---

## 12. Mẫu TAC, tệp .j và .class

Các tệp mẫu nằm trong `example/`:

| Tệp | Nội dung |
|---|---|
| `example/ex1_tac_output.txt` | Toàn bộ AST + TAC + bảng bộ tứ của `ex1_valid` |
| `example/ex12_codegen.tac.txt` | TAC đầy đủ của chương trình kiểm thử lớn |
| `example/ex12_codegen.j` | Mã Jasmin sinh bởi `-j` |
| `example/ex12_codegen.class` | Lớp Java sau khi dịch bằng `jasmin` |
| `example/ex12_codegen.javap.txt` | `javap -c -p` của `.class` |
| `example/ex12_codegen.run.txt` | Kết quả chạy chương trình |
| `example/slot_demo.upl` | Chương trình minh họa ánh xạ slot |
| `example/slot_demo.j` / `.class` / `.javap.txt` | Mã Jasmin, lớp, javap tương ứng |
| `example/slot_demo.tac.txt` | TAC của chương trình minh họa slot |

### 12.1. Trích TAC `ex12_codegen`

```text
=== THREE-ADDRESS CODE (TEXTUAL FORM) ===
    x_0 = 7
L0:
    x_1 = 100
    print x_1
    print x_0
    t0 = x_0 % 4
    print t0
    ...
    print 1024
    print 3
    print 3.5
    ...
```

### 12.2. Trích Jasmin `ex12_codegen.j`

```jasmin
.class public ex12_codegen
.super java/lang/Object

.method public static main([Ljava/lang/String;)V
    .limit stack 16
    .limit locals 47

    ; --- khởi tạo giá trị mặc định cho các biến ---
    iconst_0
    istore 1    ; x_0 : int
    iconst_0
    istore 2    ; x_1 : int
    ...
    ; = 7 - x_0
    bipush 7
    istore 1
    ; label - - L0
L0:
    ; = 100 - x_1
    bipush 100
    istore 2
    ; print x_1 - -
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 2
    invokevirtual java/io/PrintStream/println(I)V
```

### 12.3. Kiểm chứng `.class`

```bash
$ file example/ex12_codegen.class
example/ex12_codegen.class: compiled Java class data, version 46.0 (Java 1.2)

$ java -cp example ex12_codegen | head -5
100
7
3
3
15
```

`javap -c -p` trong `example/ex12_codegen.javap.txt` cho thấy mã bytecode thực tế của `main`.

---

## 13. Hạn chế và hướng phát triển

- **Chưa có tối ưu hóa**: đồ án tập trung vào đúng yêu cầu bắt buộc (Req 1–3). Có thể bổ sung gấp hằng, lan truyền bản sao, khử biểu thức con chung, loại mã chết ở mức TAC.
- **Số local chưa được tái sử dụng**: mỗi biến và mỗi temp có slot riêng. Với chương trình lớn, `.limit locals` tăng; có thể dùng phân tích liveness để tái sử dụng slot.
- **`.limit stack` cố định 16**: an toàn nhưng chưa tối thiểu; có thể tính max stack chính xác.
- **Chưa hỗ trợ hàm/thủ tục, mảng, nhập dữ liệu**: đúng theo phạm vi ngôn ngữ UPL trong đề.
- **JVM 1.8+**: Jasmin sinh bytecode phiên bản 46.0; đã kiểm thử chạy tốt trên OpenJDK 25 và Jasmin 2.5.0.

---

## 14. Phụ lục: cờ dòng lệnh và thông báo lỗi

### 14.1. Cờ dòng lệnh

```text
./upl [--tac] [-j <file.j>] [--class <Tên>] [--no-sem] [--trace] <file.upl>
```

| Cờ | Mô tả |
|---|---|
| `--tac` | In TAC dạng văn bản và bảng bộ tứ |
| `-j`, `--jasmin` | Sinh tệp Jasmin |
| `--class` | Đặt tên lớp Java |
| `--no-sem` | Bỏ qua kiểm tra ngữ nghĩa |
| `--trace` | In vết phân tích Bison |

### 14.2. Mẫu thông báo lỗi

```text
Lỗi từ vựng (dòng 3): ký tự không hợp lệ '#'
Lỗi cú pháp (dòng 3): syntax error, unexpected number, expecting ';'
Lỗi ngữ nghĩa (dòng 4): biến 'y' được gán khi chưa khai báo
Lỗi kiểu (dòng 11): điều kiện của if phải là bool, nhận được int
```

### 14.3. Tài liệu tham khảo

- Đề bài `docs/BTL01-2026 – UPL Văn phạm, SDD và SDT.pdf`.
- Yêu cầu Req 2 `docs/Requirement 2.docx`.
- Jasmin syntax: <https://jasmin.sourceforge.net/>.
- JVM Specification, Chapter 4 (class file) và Chapter 6 (instruction set).
