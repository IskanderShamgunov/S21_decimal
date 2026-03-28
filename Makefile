CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -I./tests/include -I./
TFLAGS = -lpthread -lcheck -lrt -lm -lsubunit
GCOVFLAGS = -g -O0 --coverage

SOURCE_MAIN = grbg/main.c ./*.c albert/*.c
TARGET_MAIN = main
LIB_NAME = s21_decimal
LIB_FILE = $(LIB_NAME).a
SRC_FILES = $(wildcard ./*.c) $(wildcard ./albert/*.c)
OBJ_FILES = $(SRC_FILES:.c=.o)


SOURCE_TEST = $(shell find tests/ -name "*.c")
TARGET_TEST = tests/test
# all, clean, test, s21_string.a, gcov_report

s21_decimal.a: $(LIB_FILE)
build: $(TARGET_MAIN);
test: $(TARGET_TEST);
run_test: $(TARGET_TEST)
	./$(TARGET_TEST);


$(LIB_FILE): $(OBJ_FILES)
	$(AR) rcs $@ $^
	rm -f ./*.o
	@echo "Библиотека собрана: $@"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
	@echo "Скомпилирован: $<"

$(TARGET_MAIN): $(SOURCE_MAIN)
	$(CC) $(CFLAGS) $(SOURCE_MAIN) -lm -o $(TARGET_MAIN);

$(TARGET_S21_MAIN): $(SOURCE_S21_MAIN)
	$(CC) $(CFLAGS) $(SOURCE_S21_MAIN) -o $(TARGET_S21_MAIN);

$(TARGET_TEST): $(SOURCE_TEST) $(LIB_FILE)
	$(CC) $(CFLAGS) $(GCOVFLAGS) $(SOURCE_TEST) $(LIB_FILE) $(TFLAGS) -o $(TARGET_TEST);

clean:
	rm -f s21_main main tests/test
	rm -f *.o
	rm -f s21_decimal.a
	rm -f tests/*.gcda
	rm -f tests/*.gcno
	rm -f *.info
	rm -r -f coverage_html

gcov:
	lcov --capture --directory ./tests --output-file coverage.info
	lcov --remove coverage.info '/usr/*' '*test*' -o coverage_filtered.info
	genhtml coverage_filtered.info --output-directory coverage_html