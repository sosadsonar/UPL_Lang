#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ast.h"
#include "tac.h"
#include "jasmin.h"
#include "parser.tab.h"

extern FILE *yyin;
extern int yydebug;
extern int lex_errors, syntax_errors;
extern Node *ast_root;

int main(int argc, char **argv) {
    const char *path = NULL;
    int do_sem = 1, do_tac = 0;
    const char *jasmin_out = NULL;     /* -j <file.j> : sinh Jasmin (Req 3) */
    const char *class_name = NULL;     /* --class <Name> */
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--no-sem")) do_sem = 0;
        else if (!strcmp(argv[i], "--trace")) yydebug = 1;   /* log phân tích (stderr) */
        else if (!strcmp(argv[i], "--tac")) do_tac = 1;       /* in mã TAC (Req 2) */
        else if ((!strcmp(argv[i], "-j") || !strcmp(argv[i], "--jasmin")) && i + 1 < argc)
            jasmin_out = argv[++i];                           /* xuất Java bytecode dạng Jasmin (Req 3) */
        else if (!strcmp(argv[i], "--class") && i + 1 < argc) class_name = argv[++i];
        else path = argv[i];
    }
    if (path) {
        yyin = fopen(path, "r");
        if (!yyin) { perror(path); return 2; }
    }

    yyparse();

    int sem = 0;
    if (!lex_errors && !syntax_errors && ast_root) {
        printf("=== AST ===\n");
        print_ast(ast_root, stdout);
        fflush(stdout);
        if (do_sem) sem = semantic_check(ast_root);
    }

    int total = lex_errors + syntax_errors + sem;

    /* Sinh mã trung gian TAC và Java bytecode chỉ khi chương trình không có lỗi */
    if (total == 0 && ast_root && (do_tac || jasmin_out)) {
        Quad *tac = generate_tac(ast_root);
        if (do_tac) {
            printf("\n");
            print_tac(tac, stdout);
        }
        if (jasmin_out) {
            char cname[128];
            if (class_name) snprintf(cname, sizeof cname, "%s", class_name);
            else {                                   /* lấy tên lớp từ tên tệp .j */
                const char *b = strrchr(jasmin_out, '/');
                b = b ? b + 1 : jasmin_out;
                snprintf(cname, sizeof cname, "%s", b);
                char *dot = strrchr(cname, '.');
                if (dot) *dot = '\0';
                if (!cname[0]) snprintf(cname, sizeof cname, "Main");
            }
            FILE *jf = fopen(jasmin_out, "w");
            if (!jf) { perror(jasmin_out); total++; }
            else {
                generate_jasmin(tac, jf, cname);
                fclose(jf);
                printf("\nĐã sinh Jasmin: %s (lớp %s)\n", jasmin_out, cname);
            }
        }
        free_tac(tac);
    }

    if (total == 0) printf("\nKết quả: chương trình hợp lệ.\n");
    else {
        if (lex_errors || syntax_errors)
            printf("\nKhông tạo AST đầy đủ do có lỗi.\n");
        printf("Kết quả: %d lỗi từ vựng, %d lỗi cú pháp, %d lỗi ngữ nghĩa/kiểu.\n",
               lex_errors, syntax_errors, sem);
    }
    free_ast(ast_root);
    return total ? 1 : 0;
}