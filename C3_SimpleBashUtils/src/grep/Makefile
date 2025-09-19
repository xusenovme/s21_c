CC = gcc
CFLAGS = -c -Wall -Werror -Wextra
CFLAGS_WC = -Wall -Werror -Wextra
all: clean s21_grep

s21_grep: s21_grep.o
	$(CC) $(CFLAGS_WC) s21_grep.o -o s21_grep

s21_grep.o:
	$(CC) $(CFLAGS) s21_grep.c


clean:
	rm -rf *.o *.out s21_grep

rebuild: clean all

testgrep: s21_grep
	
test_clang:
	cp ../../materials/linters/.clang-format .clang-format
	clang-format -n *.c
	clang-format -n *.h