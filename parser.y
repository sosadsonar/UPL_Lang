%code requires {
#include "ast.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

int  yylex(void);
void yyerror(const char *msg);

extern int line_num;
int syntax_errors = 0;
Node *ast_root = NULL;
%}

%locations
%define parse.error verbose
%define parse.trace            /* cho phép --trace: in log shift/reduce của Bison */

%union {
    int   num;
    char *str;
    Node *node;
}

/* ---------- Token ---------- */
%token BEGIN_KW "begin"  END_KW "end"
%token INT_TYPE "int"    BOOL_TYPE "bool"
%token FLOAT_TYPE "float" DOUBLE_TYPE "double" CHAR_TYPE "char" STRING_TYPE "string"
%token IF "if" THEN "then" ELSE "else"
%token DO "do" WHILE "while" FOR "for" PRINT "print"
%token GE ">=" LE "<=" NE "!=" EQ "=="
%token POW "**" SHL "<<" SHR ">>"
%token SHL_ASSIGN "<<=" SHR_ASSIGN ">>="
%token AND "&&" OR "||"
%token <str> ID "identifier" BOOL_LIT "boolean literal"
%token <str> FLOAT_LIT "float literal" DOUBLE_LIT "double literal"
%token <str> CHAR_LIT "char literal" STRING_LIT "string literal"
%token <num> NUM "number"

/* ---------- Độ ưu tiên (thấp -> cao) ---------- */
%nonassoc LOWER_THAN_ELSE        /* if-then  không có else */
%nonassoc ELSE                   /* dangling else: else gắn với if gần nhất */

%left  OR
%left  AND
%left  '|'
%left  '^'
%left  '&'
%nonassoc EQ NE '<' '>' LE GE
%left  SHL SHR
%left  '+' '-'
%left  '*' '/' '%'
%right POW
%right '!' UMINUS

%type <num>  type
%type <node> stmt_list stmt block decl_stmt assign_stmt if_stmt
%type <node> do_while_stmt for_stmt print_stmt init_for opt_expr opt_assign
%type <node> expr paren_expr

%destructor { free($$); } <str>
%destructor { free_ast($$); } <node>

%start program

%%

program
    : BEGIN_KW stmt_list END_KW        { ast_root = mk_program(@1.first_line, $2); }
    ;

stmt_list
    : /* rỗng */                       { $$ = NULL; }
    | stmt_list stmt                   { $$ = list_append($1, $2); }
    ;

stmt
    : decl_stmt ';'                    { $$ = $1; }
    | assign_stmt ';'                  { $$ = $1; }
    | if_stmt                          { $$ = $1; }
    | do_while_stmt                    { $$ = $1; }
    | for_stmt                         { $$ = $1; }
    | print_stmt ';'                   { $$ = $1; }
    | block                            { $$ = $1; }
    /* ---- phục hồi lỗi: bỏ qua đến ';' rồi phân tích tiếp ---- */
    | error ';'                        { $$ = NULL; yyerrok; }
    /* ---- phục hồi lỗi: gặp đầu câu lệnh khác, '}' hoặc 'end' thì dừng, không nuốt token ---- */
    | error                            { $$ = NULL; }
    ;

block
    : '{' stmt_list '}'                { $$ = mk_block(@1.first_line, $2); }
    ;

type
    : INT_TYPE                         { $$ = T_INT; }
    | BOOL_TYPE                        { $$ = T_BOOL; }
    | FLOAT_TYPE                       { $$ = T_FLOAT; }
    | DOUBLE_TYPE                      { $$ = T_DOUBLE; }
    | CHAR_TYPE                        { $$ = T_CHAR; }
    | STRING_TYPE                      { $$ = T_STRING; }
    ;

decl_stmt
    : type ID                          { $$ = mk_decl(@2.first_line, $1, $2, NULL); }
    | type ID '=' expr                 { $$ = mk_decl(@2.first_line, $1, $2, $4); }
    ;

assign_stmt
    : ID '=' expr                      { $$ = mk_assign(@1.first_line, $1, "=",   $3); }
    | ID SHL_ASSIGN expr               { $$ = mk_assign(@1.first_line, $1, "<<=", $3); }
    | ID SHR_ASSIGN expr               { $$ = mk_assign(@1.first_line, $1, ">>=", $3); }
    ;

/* ( expr ) dùng chung cho if / do-while / print; có phục hồi lỗi bên trong ngoặc */
paren_expr
    : '(' expr ')'                     { $$ = $2; }
    | '(' error ')'                    { $$ = NULL; yyerrok; }
    ;

if_stmt
    : IF paren_expr THEN stmt %prec LOWER_THAN_ELSE
                                       { $$ = mk_if(@1.first_line, $2, $4, NULL); }
    | IF paren_expr THEN stmt ELSE stmt
                                       { $$ = mk_if(@1.first_line, $2, $4, $6); }
    ;

do_while_stmt
    : DO stmt WHILE paren_expr ';'     { $$ = mk_dowhile(@1.first_line, $2, $4); }
    ;

for_stmt
    : FOR '(' init_for ';' opt_expr ';' opt_assign ')' stmt
                                       { $$ = mk_for(@1.first_line, $3, $5, $7, $9); }
    | FOR '(' error ')' stmt           { $$ = NULL; free_ast($5); yyerrok; }
    ;

init_for
    : decl_stmt                        { $$ = $1; }
    | assign_stmt                      { $$ = $1; }
    | /* rỗng */                       { $$ = NULL; }
    ;

opt_expr
    : expr                             { $$ = $1; }
    | /* rỗng */                       { $$ = NULL; }
    ;

opt_assign
    : assign_stmt                      { $$ = $1; }
    | /* rỗng */                       { $$ = NULL; }
    ;

print_stmt
    : PRINT paren_expr                 { $$ = mk_print(@1.first_line, $2); }
    ;

/* Biểu thức: độ ưu tiên/kết hợp khai báo ở trên, tương đương văn phạm phân tầng
   || < && < | < ^ < & < (so sánh) < (<< >>) < (+ -) < (* / %) < ** < (! -) < primary */
expr
    : expr OR  expr                    { $$ = mk_binop(@2.first_line, "||", $1, $3); }
    | expr AND expr                    { $$ = mk_binop(@2.first_line, "&&", $1, $3); }
    | expr '|' expr                    { $$ = mk_binop(@2.first_line, "|",  $1, $3); }
    | expr '^' expr                    { $$ = mk_binop(@2.first_line, "^",  $1, $3); }
    | expr '&' expr                    { $$ = mk_binop(@2.first_line, "&",  $1, $3); }
    | expr EQ  expr                    { $$ = mk_binop(@2.first_line, "==", $1, $3); }
    | expr NE  expr                    { $$ = mk_binop(@2.first_line, "!=", $1, $3); }
    | expr '<' expr                    { $$ = mk_binop(@2.first_line, "<",  $1, $3); }
    | expr '>' expr                    { $$ = mk_binop(@2.first_line, ">",  $1, $3); }
    | expr LE  expr                    { $$ = mk_binop(@2.first_line, "<=", $1, $3); }
    | expr GE  expr                    { $$ = mk_binop(@2.first_line, ">=", $1, $3); }
    | expr SHL expr                    { $$ = mk_binop(@2.first_line, "<<", $1, $3); }
    | expr SHR expr                    { $$ = mk_binop(@2.first_line, ">>", $1, $3); }
    | expr '+' expr                    { $$ = mk_binop(@2.first_line, "+",  $1, $3); }
    | expr '-' expr                    { $$ = mk_binop(@2.first_line, "-",  $1, $3); }
    | expr '*' expr                    { $$ = mk_binop(@2.first_line, "*",  $1, $3); }
    | expr '/' expr                    { $$ = mk_binop(@2.first_line, "/",  $1, $3); }
    | expr '%' expr                    { $$ = mk_binop(@2.first_line, "%",  $1, $3); }
    | expr POW expr                    { $$ = mk_binop(@2.first_line, "**", $1, $3); }
    | '!' expr                         { $$ = mk_unop(@1.first_line, "!", $2); }
    | '-' expr %prec UMINUS            { $$ = mk_unop(@1.first_line, "-", $2); }
    | '(' expr ')'                     { $$ = $2; }
    | ID                               { $$ = mk_id(@1.first_line, $1); }
    | NUM                              { $$ = mk_num(@1.first_line, $1); }
    | BOOL_LIT                         { $$ = mk_bool(@1.first_line, $1); }
    | FLOAT_LIT                        { $$ = mk_real(@1.first_line, T_FLOAT,  $1); }
    | DOUBLE_LIT                       { $$ = mk_real(@1.first_line, T_DOUBLE, $1); }
    | CHAR_LIT                         { $$ = mk_char(@1.first_line, $1); }
    | STRING_LIT                       { $$ = mk_str(@1.first_line, $1); }
    ;

%%

void yyerror(const char *msg) {
    syntax_errors++;
    fprintf(stderr, "Lỗi cú pháp (dòng %d): %s\n", yylloc.first_line, msg);
}
