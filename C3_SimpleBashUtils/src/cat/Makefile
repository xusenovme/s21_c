CC = gcc
CFLAGS = -c -Wall -Werror -Wextra -std=c11
CFLAGS_WC = -Wall -Werror -Wextra -std=c11

all: clean s21_cat

s21_cat: s21_cat.o
	$(CC) $(CFLAGS_WC) s21_cat.o -o s21_cat

s21_cat.o: s21_cat.c s21_cat.h
	$(CC) $(CFLAGS) s21_cat.c

clean:
	rm -rf *.o *.out s21_cat

rebuild: clean all

test_clang:
	cp ../../materials/linters/.clang-format .clang-format
	clang-format -n *.c
	clang-format -n *.h
