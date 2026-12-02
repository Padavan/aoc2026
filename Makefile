CC=clang-16
LINTER=clang-tidy-16
FORMATTER=clang-format-16

BUILD_DIR := build
BIN_DIR := bin
BUILD_TEST_DIR := build

CFLAGS=-g -std=c11 -O0 -Wall -Wextra -pedantic -fsanitize=address -fno-omit-frame-pointer -I./src
# -I./$(INCLUDE_DIR) 

SRCS := $(shell find src -name *.c -not -name "main.c" -exec basename {} \;)
TSTS := $(shell find tests -name *.c -exec basename {} \;)

EXE_OBJS = build/main.o
EXE_FILES = src/main.c
SHARED_OBJS = $(patsubst %.c,build/%.o,$(SRCS))
SHARED_FILES = $(patsubst %.c,src/%.o,$(SRCS))
TEST_OBJS = $(patsubst %.c,build/%.o,$(TSTS))
TEST_FILES = $(patsubst %.c,tests/%.o,$(TSTS))

### TARGETS ###

all: init bin/advent2026

build/%_test.o: tests/%_test.c
	$(CC) -c -o $@ $< $(CFLAGS)

build/%.o: src/%.c
	@echo "Making object $@"
	$(CC) -c -o $@ $< $(CFLAGS)


bin/advent2026: $(EXE_OBJS) $(SHARED_OBJS)
	@echo "Making executable"
	$(CC) $(CFLAGS) -o $@ $^

bin/test_runner: $(SHARED_OBJS) $(TEST_OBJS)
	@$(CC) $(CFLAGS) $(SHARED_OBJS) $(TEST_OBJS) -pthread -lrt -lm -lsubunit -lcheck -o bin/test_runner

lint:
	@echo "Linting..."
	@$(LINTER) src/*  -- $(CFLAGS)

format:
	@echo "Formatting..."
	@$(FORMATTER) --style=Webkit -i src/*

init:
	@mkdir -p $(BUILD_DIR) $(BIN_DIR)

clean:
	@echo "Cleaning directory: $(BUILD_DIR) $(BIN_DIR)"
	@rm -rf $(BUILD_DIR) $(BIN_DIR) $(BUILD_TEST_DIR)

run: bin/advent2026
	./bin/advent2026

test: bin/test_runner
	./bin/test_runner

memcheck: init bin/advent2026
	valgrind --tool=memcheck --track-origins=yes --leak-check=full --show-leak-kinds=all -s ./bin/advent2026

.PHONY: clean lint format test memcheck init all run
