CC      := clang
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic
CPPFLAGS := -Iinclude
LDFLAGS := -v

# Link against realtime library only on Linux
ifeq ($(shell uname -s),Linux)
TEST_LDFLAGS := -lrt
else
TEST_LDFLAGS :=
endif

SRC := $(filter-out src/test.c, $(wildcard src/*.c src/*/*.c src/*/*/*.c))

# src/main.c \
# src/days.c \
# $(wildcard src/days/*.c) \
# $(wildcard src/std/*.c) \
# $(wildcard src/util/*.c)

TEST_SRC := $(wildcard tests/src/*.c tests/src/*/*.c tests/src/*/*/*.c)

# tests/src/test_runner.c \
# tests/src/test_utils.c \
# tests/src/test_utilities.c \
# $(wildcard tests/src/days/*.c) \
# $(wildcard tests/src/std/*.c) \
# $(wildcard tests/src/util/*.c)

OBJ_DEBUG   := $(SRC:src/%.c=build/debug/%.o)
OBJ_RELEASE := $(SRC:src/%.c=build/release/%.o)

TEST_OBJ_DEBUG := $(TEST_SRC:tests/src/%.c=build/test/debug/%.o) \
                  $(filter-out build/debug/main.o, $(OBJ_DEBUG))

BIN_DEBUG   := build/debug/aoc2016
BIN_RELEASE := build/release/aoc2016
TEST_BIN_DEBUG := build/test/aoc2016_test

.PHONY: all debug release clean test test-debug test-day test-memcheck run help

all: debug

help: ## Show this help message
	@grep -E '^[a-zA-Z_-]+:.*## ' $(MAKEFILE_LIST) | sed 's/^.*:\([a-zA-Z_-]*\):.*## /\1\t/' | column -t -s $$'\t'

run: debug ## Run debug binary with: make run -- [args]
	./$(BIN_DEBUG) $(filter-out -- $@,$(MAKECMDGOALS))

debug: CFLAGS += -O0 -g ## Build debug binary
debug: $(BIN_DEBUG)

release: CFLAGS += -O3 -DNDEBUG ## Build release binary
release: $(BIN_RELEASE)

# Test targets
test-debug: CFLAGS += -O0 -g -DTEST_BUILD ## Build test binary
test-debug: CPPFLAGS += -Itests/include
test-debug: $(TEST_BIN_DEBUG)

test: test-debug ## Run all tests
	@echo "Running tests..."
	@./$(TEST_BIN_DEBUG)

test-day: ## Run tests for specific day: make test-day DAY=N
	@if [ -z "$(DAY)" ]; then \
		echo "Usage: make test-day DAY=N"; \
		exit 1; \
	fi
	@echo "Running tests for Day $(DAY)..."
	@./$(TEST_BIN_DEBUG) --filter=Day$(DAY)

test-memcheck: test-debug ## Run memory check with valgrind
	@echo "Running memory check..."
	@if command -v valgrind >/dev/null 2>&1; then \
		valgrind --leak-check=full --show-leak-kinds=all ./$(TEST_BIN_DEBUG); \
	else \
		echo "Valgrind not installed."; \
	fi

$(BIN_DEBUG): $(OBJ_DEBUG)
	$(CC) $^ -o $@ $(LDFLAGS)

$(BIN_RELEASE): $(OBJ_RELEASE)
	$(CC) $^ -o $@ $(LDFLAGS)

$(TEST_BIN_DEBUG): $(TEST_OBJ_DEBUG)
	$(CC) $^ -o $@ $(LDFLAGS) $(TEST_LDFLAGS)

build/debug/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build/release/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build/test/debug/%.o: tests/src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(OBJ_DEBUG:.o=.d)
-include $(OBJ_RELEASE:.o=.d)

clean: ## Remove all build artifacts
	rm -rf build

test-clean: ## Remove test build artifacts
	rm -rf build/test
