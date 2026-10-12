#include <stdio.h>
#include <string.h>
#include "ast.h"
#include "parser.tab.h"

extern FILE *yyin;
extern int yydebug;
extern int lex_errors, syntax_errors;
extern Node *ast_root;

int main(int argc, char **argv) {
    const char *path = NULL;
    int do_sem = 1;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--no-sem")) do_sem = 0;
        else if (!strcmp(argv[i], "--types")) check_types = 1;
        else if (!strcmp(argv[i], "--trace")) yydebug = 1;   /* log phân tích (stderr) */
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
