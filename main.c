#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#ifdef _WIN32
#include <process.h>
#else
#include <unistd.h>
#include <sys/wait.h>
#endif
#include "ast.h"
#include "tac.h"
#include "jasmin.h"
#include "diag.h"
#include "parser.tab.h"

extern FILE *yyin;
extern int yydebug;
extern int lex_errors, syntax_errors;
extern Node *ast_root;

static const char *base_name(const char *path) {
    const char *b = path;
    for (const char *p = path; *p; p++)
        if (*p == '/' || *p == '\\') b = p + 1;
    return b;
}

/* <thư mục>/<tên>.upl -> <thư mục>/<tên><ext> */
static char *with_ext(const char *path, const char *ext) {
    const char *base = base_name(path);
    const char *dot = strrchr(base, '.');
    size_t stem = (dot && dot != base) ? (size_t)(dot - path) : strlen(path);
    char *r = malloc(stem + strlen(ext) + 1);
    memcpy(r, path, stem);
    strcpy(r + stem, ext);
    return r;
}

/* Chạy chương trình ngoài (không qua shell); trả về mã thoát, -1 nếu không chạy được */
static int run_program(const char **args) {
#ifdef _WIN32
    char *quoted[8] = {0};                  /* _spawnvp không tự thêm dấu ngoặc kép */
    for (int i = 0; args[i]; i++) {
        quoted[i] = malloc(strlen(args[i]) + 3);
        sprintf(quoted[i], "\"%s\"", args[i]);
    }
    return (int)_spawnvp(_P_WAIT, args[0], (const char *const *)quoted);
#else
    pid_t pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) {
        dup2(2, 1);                         /* thông báo của Jasmin đưa ra stderr */
        execvp(args[0], (char *const *)args);
        _exit(127);
    }
    int status;
    if (waitpid(pid, &status, 0) < 0 || !WIFEXITED(status)) return -1;
    return WEXITSTATUS(status);
#endif
}

static int write_jasmin(Quad *tac, const char *file, const char *class_name) {
    FILE *f = fopen(file, "w");
    if (!f) { diag_error("JVM", 0, "Cannot write %s", file); return 0; }
    generate_jasmin(tac, f, class_name);
    fclose(f);
    return 1;
}

/* Dịch .j -> .class. Tìm Jasmin theo thứ tự: biến môi trường JASMIN_JAR,
   jasmin.jar cạnh trình biên dịch, lệnh `jasmin` trong PATH. */
static int assemble(const char *compiler, const char *dir, const char *j_file) {
    const char *jar = getenv("JASMIN_JAR");
    char local[1024];
    snprintf(local, sizeof local, "%.*sjasmin.jar", (int)(base_name(compiler) - compiler), compiler);
    if (!jar) {
        FILE *f = fopen(local, "rb");
        if (f) { fclose(f); jar = local; }
    }
    const char *args[8];
    int n = 0;
    if (jar) { args[n++] = "java"; args[n++] = "-jar"; args[n++] = jar; }
    else args[n++] = "jasmin";
    args[n++] = "-d"; args[n++] = dir; args[n++] = j_file; args[n] = NULL;
    fflush(NULL);
    return run_program(args);
}

int main(int argc, char **argv) {
    const char *path = NULL;
    int do_sem = 1, do_tac = 0;
    const char *jasmin_out = NULL;     /* -j <file.j> : sinh Jasmin (Req 3) */
    const char *class_name = NULL;     /* --class <Name> */
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--no-sem")) do_sem = 0;
        else if (!strcmp(argv[i], "--no-trace")) yydebug = 1;   /* log phân tích (stderr) */
        else if (!strcmp(argv[i], "--tac")) do_tac = 1;       /* in mã TAC (Req 2) */
        else if ((!strcmp(argv[i], "-j") || !strcmp(argv[i], "--jasmin")) && i + 1 < argc)
            jasmin_out = argv[++i];                           /* xuất Java bytecode dạng Jasmin (Req 3) */
        else if (!strcmp(argv[i], "--class") && i + 1 < argc) class_name = argv[++i];
        else path = argv[i];
    }
    if (!path) {
        fprintf(stderr, "Cách dùng: %s <tệp.upl>\n", argv[0]);
        return 2;
    }
    const char *source = base_name(path);
    char *tac_file = with_ext(path, ".tac"), *j_file = with_ext(path, ".j");
    char *log_file = with_ext(path, ".log"), *class_file = with_ext(path, ".class");
    char *name = with_ext(source, "");                 /* tên lớp Java = tên tệp nguồn */

    if (!strcmp(path, tac_file) || !strcmp(path, j_file) ||
        !strcmp(path, log_file) || !strcmp(path, class_file)) {
        fprintf(stderr, "%s: phần mở rộng trùng với tệp đầu ra\n", path);
        return 2;
    }
    /* xóa kết quả của lần biên dịch trước để không bị nhầm khi lần này thất bại */
    remove(tac_file); remove(j_file); remove(log_file); remove(class_file);

    int sem = 0, have_symbols = 0, have_tac = 0;
    Quad *tac = NULL;

    yyin = fopen(path, "r");
    if (!yyin) diag_error("OTH", 0, "Cannot open input file %s", source);
    else {
        yyparse();
        fclose(yyin);

        if (!lex_errors && !syntax_errors) {
            if (!ast_root) diag_error("AST", 0, "Cannot construct the AST");
            else {
                printf("=== AST ===\n");
                print_ast(ast_root, stdout);
                fflush(stdout);
                if (do_sem) { sem = semantic_check(ast_root); have_symbols = 1; }
            }
        }
    }

    /* Sinh TAC, Jasmin và .class chỉ khi chương trình không có lỗi */
    if (diag_count() == 0) {
        tac = generate_tac(ast_root);
        have_tac = 1;
        if (do_tac) {
            printf("\n");
            print_tac(tac, stdout);
        }
        FILE *tf = fopen(tac_file, "w");
        if (!tf) diag_error("TAC", 0, "Cannot write %s", tac_file);
        else { print_tac(tac, tf); fclose(tf); }

        if (write_jasmin(tac, j_file, name)) {
            size_t len = (size_t)(source - path);       /* thư mục chứa tệp nguồn */
            char *dir = malloc(len + 2);
            if (len == 0) strcpy(dir, ".");
            else { memcpy(dir, path, len); dir[len > 1 ? len - 1 : len] = '\0'; }

            int rc = assemble(argv[0], dir, j_file);
            FILE *cf = fopen(class_file, "rb");
            if (cf) fclose(cf);
            if (rc != 0 || !cf)
                diag_error("JVM", 0, "Jasmin failed to generate %s.class (is Java/Jasmin installed?)", name);
            free(dir);
        }

        if (jasmin_out) {                              /* -j: ghi thêm một bản .j */
            char *cname = with_ext(base_name(jasmin_out), "");
            if (write_jasmin(tac, jasmin_out, class_name ? class_name : cname))
                printf("\nĐã sinh Jasmin: %s (lớp %s)\n", jasmin_out, class_name ? class_name : cname);
            free(cname);
        }
    }

    FILE *lf = fopen(log_file, "w");
    if (!lf) { perror(log_file); return 2; }
    diag_write_log(lf, source, have_symbols, have_tac, tac);
    fclose(lf);

    int total = diag_count();
    if (total == 0) printf("\nKết quả: chương trình hợp lệ.\n");
    else {
        if (lex_errors || syntax_errors)
            printf("\nKhông tạo AST đầy đủ do có lỗi.\n");
        printf("Kết quả: %d lỗi từ vựng, %d lỗi cú pháp, %d lỗi ngữ nghĩa/kiểu.\n",
               lex_errors, syntax_errors, sem);
    }
    free_tac(tac);
    free_ast(ast_root);
    free(tac_file); free(j_file); free(log_file); free(class_file); free(name);
    return total ? 1 : 0;
}
