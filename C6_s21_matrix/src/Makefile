CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
SRC = s21_matrix.c
OBJ = $(SRC:.c=.o)
LIB = s21_matrix.a

TEST_DIR = tests
TEST_SRC = $(TEST_DIR)/test.c
TEST_EXEC = test_exec

CHECK_LIBS = -lcheck -lsubunit -lm

.PHONY: all clean test gcov_report

all: $(LIB)

$(LIB): $(OBJ)
	ar rcs $(LIB) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LIB)
	$(CC) $(CFLAGS) $(TEST_SRC) -I. -L. -l:$(LIB) $(CHECK_LIBS) -o $(TEST_EXEC)
	./$(TEST_EXEC)

gcov_report: clean
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $(SRC) -o $(OBJ)
	ar rcs $(LIB) $(OBJ)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(TEST_SRC) -I. -L. -l:$(LIB) $(CHECK_LIBS) -o $(TEST_EXEC)
	./$(TEST_EXEC)
	gcov $(SRC) > /dev/null
	lcov -t "matrix_test" -o coverage.info -c -d .
	genhtml coverage.info -o gcov_report
	@echo "🟢 Coverage report generated in gcov_report/index.html"

clean:
	rm -f *.o *.a *.gc* *.info $(TEST_EXEC)
	rm -rf gcov_report
