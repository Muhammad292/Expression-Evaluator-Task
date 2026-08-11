CC = gcc
CFLAGS = -Wall -g -I.
INPUT ?= sample_input.txt

all: evaluator

run: evaluator
	./evaluator $(INPUT)

test: evaluator
	bash test_cases.sh

parser.tab.c parser.tab.h: parser.y symtab.h
	bison -d -o parser.tab.c parser.y

lex.yy.c: lexer.l parser.tab.h
	flex -o lex.yy.c lexer.l

evaluator: parser.tab.c lex.yy.c symtab.c main.c
	$(CC) $(CFLAGS) -o evaluator parser.tab.c lex.yy.c symtab.c main.c

clean:
	rm -f evaluator parser.tab.c parser.tab.h lex.yy.c *.o

.PHONY: all run test clean
