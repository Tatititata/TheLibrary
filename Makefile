# Компилятор и флаги
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g -O0
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
CHECK_LIBS = -lcheck -lsubunit -lrt -lpthread -lm

# Пути
TEST_DIR = ./tests
OBJ_DIR = ./build

STATIC_LIB = ./s21_string.a
TEST_EXECUTABLES = $(patsubst $(TEST_DIR)/test_%.c, $(TEST_DIR)/test_%, $(wildcard $(TEST_DIR)/test_*.c)) #собираем все сишные файлы в build .o

SOURCES = $(wildcard ./s21_*.c) #поиск файлов
OBJECTS = $(patsubst ./%.c, $(OBJ_DIR)/%.o, $(SOURCES)) #замена .c на .0

all: $(STATIC_LIB)

$(STATIC_LIB): $(OBJECTS)
	ar rcs $@ $^

$(OBJ_DIR)/%.o: ./%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

tests:
	$(MAKE) -C tests/ test

gcov_report:
	$(MAKE) -C tests/ coverage

valgrind:
	$(MAKE) -C tests/  valgrind-run

clean:
	rm -f $(STATIC_LIB)
	rm -rf $(OBJ_DIR)
	$(MAKE) -C tests/ clean

.PHONY: all tests tests gcov_report clean clean_tests cl cpp

cl:
	cp ../materials/linters/.clang-format .clang-format
	find . -type f -name "*.cc" -o -name "*.h" | xargs clang-format -i
	rm -f .clang-format

cpp: 
	cppcheck --enable=all --force --error-exitcode=1 --std=c11 \
	--suppress=missingIncludeSystem --inconclusive \
	--language=c --check-level=exhaustive --verbose ../src
