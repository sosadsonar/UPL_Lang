%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.tab.h"

int line_num = 1;
int lex_errors = 0;

/* gắn số dòng của token hiện tại vào yylloc để parser/AST dùng */
#define YY_USER_ACTION yylloc.first_line = yylloc.last_line = line_num;
%}

%option noyywrap

EXP     [eE][+-]?[0-9]+
REAL    ([0-9]+\.[0-9]+{EXP}?|[0-9]+{EXP})

%%

"/*"([^*]|\*+[^/*])*\*+"/"    {
    /* Bỏ qua comment nhiều dòng và cập nhật số dòng */
    for (int i = 0; yytext[i] != '\0'; i++)
        if (yytext[i] == '\n') line_num++;
}
"/*"                          {
    fprintf(stderr, "Lỗi từ vựng (dòng %d): comment '/*' không được đóng bằng '*/'\n", line_num);
    lex_errors++;
    yyterminate();
}
"//".*                        { /* Bỏ qua comment 1 dòng */ }

"begin"                       { return BEGIN_KW; }
"end"                         { return END_KW; }
"int"                         { return INT_TYPE; }
"bool"                        { return BOOL_TYPE; }
"float"                       { return FLOAT_TYPE; }
"double"                      { return DOUBLE_TYPE; }
"char"                        { return CHAR_TYPE; }
"string"                      { return STRING_TYPE; }
"if"                          { return IF; }
"then"                        { return THEN; }
"else"                        { return ELSE; }
"do"                          { return DO; }
"while"                       { return WHILE; }
"for"                         { return FOR; }
"print"                       { return PRINT; }
"true"                        { yylval.str = strdup(yytext); return BOOL_LIT; }
"false"                       { yylval.str = strdup(yytext); return BOOL_LIT; }

">="                          { return GE; }
"<="                          { return LE; }
"!="                          { return NE; }
"=="                          { return EQ; }
">"                           { return '>'; }
"<"                           { return '<'; }

"**"                          { return POW; }
"<<="                         { return SHL_ASSIGN; }
">>="                         { return SHR_ASSIGN; }
"<<"                          { return SHL; }
">>"                          { return SHR; }

"&&"                          { return AND; }
"||"                          { return OR; }
"!"                           { return '!'; }

"&"                           { return '&'; }
"|"                           { return '|'; }
"^"                           { return '^'; }

"="                           { return '='; }
"+"                           { return '+'; }
"-"                           { return '-'; }
"*"                           { return '*'; }
"/"                           { return '/'; }
"%"                           { return '%'; }

";"                           { return ';'; }
"("                           { return '('; }
")"                           { return ')'; }
"{"                           { return '{'; }
"}"                           { return '}'; }

[a-zA-Z]+[0-9]*               { yylval.str = strdup(yytext); return ID; }
[a-zA-Z]+[0-9]+[a-zA-Z][a-zA-Z0-9]* {
    /* chữ số chỉ được nằm ở cuối định danh, vd: a1b là sai */
    fprintf(stderr, "Lỗi từ vựng (dòng %d): định danh '%s' không hợp lệ (chữ số chỉ được ở cuối)\n",
            line_num, yytext);
    lex_errors++;
    yylval.str = strdup(yytext);
    return ID;      /* vẫn trả về ID để parser không bị lỗi dây chuyền */
}
{REAL}[fF]                    { yylval.str = strdup(yytext); return FLOAT_LIT; }
{REAL}                        { yylval.str = strdup(yytext); return DOUBLE_LIT; }
[0-9]+\.                      {
    fprintf(stderr, "Lỗi từ vựng (dòng %d): số thực '%s' không hợp lệ (thiếu phần thập phân)\n",
            line_num, yytext);
    lex_errors++;
    yylval.str = strdup(yytext);
    return DOUBLE_LIT;
}
[0-9]+                        { yylval.num = atoi(yytext); return NUM; }

\"([^"\\\n]|\\.)*\"          { yylval.str = strdup(yytext); return STRING_LIT; }
\"([^"\\\n]|\\.)*            {
    fprintf(stderr, "Lỗi từ vựng (dòng %d): chuỗi ký tự không được đóng bằng dấu \"\n", line_num);
    lex_errors++;
    yylval.str = strdup(yytext);
    return STRING_LIT;
}
'([^'\\\n]|\\.)'             { yylval.str = strdup(yytext); return CHAR_LIT; }
'[^'\n]*'?                    {
    fprintf(stderr, "Lỗi từ vựng (dòng %d): hằng ký tự %s không hợp lệ (phải đúng 1 ký tự và đóng bằng ')\n",
            line_num, yytext);
    lex_errors++;
    yylval.str = strdup(yytext);
    return CHAR_LIT;
}

[ \t\r]+                      { /* Bỏ qua khoảng trắng */ }
\n                            { line_num++; }

.                             {
    fprintf(stderr, "Lỗi từ vựng (dòng %d): ký tự không hợp lệ '%s'\n", line_num, yytext);
    lex_errors++;
}

%%
