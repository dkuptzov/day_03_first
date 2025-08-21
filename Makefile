CC := gcc
CFLAGS1=-Wall -Wextra -Werror -std=c11
CFLAGS=-Wall -Wextra -Werror -std=c11 -I/opt/homebrew/Cellar/check/0.15.2/include/ -D_THREAD_SAFE
LDFLAGS=-L/opt/homebrew/Cellar/check/0.15.2/lib
TEST_FLAGS=-lcheck -lm -pthread
GREP=s21_decimal.c s21_decimal_test.c s21_arithmetic.c s21_comparison.c s21_conversion.c s21_other_functions.c
QUEST1=s21_decimal_test
LM=-lm

SRC=$(wildcard ./*.c)
OBJ=$(SRC:.c=.o)

UNAME=$(shell uname -s)

ifeq ($(UNAME), Linux)
	LIBS=-lcheck -lm -lrt -lpthread -lsubunit
endif

ifeq ($(UNAME), Darwin)
	LIBS=-lcheck
endif

all: clean s21_decimal.a

decimal_test: $(GREP)
	$(CC) $(CFLAGS1) $^ -o $(QUEST1) $(LM)

s21_decimal.a: $(OBJ)
	ar rcs $@ $^
	ranlib $@

test: s21_test.a
	$(CC) $(CFLAGS) ./tests/*.c s21_decimal.a $(TEST_FLAGS) -o $@
	./$@

gcov_report: clean
	$(CC) $(CFLAGS) --coverage ./tests/*.c ./*.c $(TEST_FLAGS) -o gcov_test
	./gcov_test
	lcov -t "gcov_test" -c -d . -o gcov_test.info
	genhtml -o report gcov_test.info
	rm -f *.gcda *.gcno gcov_test.info gcov_test
	open report/index.html
#	firefox report/index.html 

clang:
	cp ../materials/linters/.clang-format .
	clang-format -n --style=file *.c *.h tests/*.c tests/*.h
	clang-format -i --style=file *.c *.h tests/*.c tests/*.h
	rm ./.clang-format

clean:
	rm -f $(OBJ) s21_decimal.a test gcov_test *.gcda *.gcno *.info
	rm -rf report