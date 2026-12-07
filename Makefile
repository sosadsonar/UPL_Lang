all: upl

parser.tab.c parser.tab.h: parser.y
	bison -d -Wcounterexamples parser.y

lex.yy.c: lexer.l parser.tab.h
	flex lexer.l

upl: parser.tab.c lex.yy.c ast.c tac.c jasmin.c diag.c main.c ast.h tac.h jasmin.h diag.h
	gcc -Wall -o upl parser.tab.c lex.yy.c ast.c tac.c jasmin.c diag.c main.c

clean:
	rm -f upl parser.tab.c parser.tab.h lex.yy.c
