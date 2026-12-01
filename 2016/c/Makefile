MAKEFLAGS += -j8

CC      := clang
CFLAGS  := -std=c23 -Wall -Wextra -Wpedantic -fPIC

# bstd (personal C std library) — resolved via pkgconf/pkg-config
ifneq ($(filter-out clean test-clean help,$(or $(MAKECMDGOALS),debug)),)
BSTD_CFLAGS := $(shell pkgconf --cflags bstd)
BSTD_LIBS   := $(shell pkgconf --libs bstd)
endif

CPPFLAGS := -Iinclude $(BSTD_CFLAGS)
LDFLAGS := -v $(BSTD_LIBS)

# Platform-specific settings
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Linux)
DYLIB_EXT  := .so
DYLIB_FLAG := -shared
DL_LIBS    := -ldl -lrt
else
DYLIB_EXT  := .dylib
DYLIB_FLAG := -dynamiclib
DL_LIBS    :=
endif

SRC := $(filter-out src/test.c, $(wildcard src/*.c src/*/*.c src/*/*/*.c))
TEST_SRC := $(filter-out tests/src/test_runner.c, $(wildcard tests/src/*.c tests/src/*/*.c tests/src/*/*/*.c))

OBJ_DEBUG   := $(SRC:src/%.c=build/debug/%.o)
OBJ_RELEASE := $(SRC:src/%.c=build/release/%.o)

# Source objects minus main — linked into every test dylib
SRC_OBJ_NO_MAIN := $(filter-out build/debug/main.o, $(OBJ_DEBUG))

# Each test source becomes a dylib
TEST_DYLIBS := $(patsubst tests/src/%.c,build/test/%$(DYLIB_EXT),$(TEST_SRC))
TEST_OBJS   := $(patsubst tests/src/%.c,build/test/%.o,$(TEST_SRC))
TEST_RUNNER := build/test/test_runner

BIN_DEBUG   := build/debug/aoc2016
BIN_RELEASE := build/release/aoc2016

.PHONY: all debug release clean test test-memcheck run help test-clean

all: debug

help: ## Show this help message
	@grep -E '^[a-zA-Z_-]+:.*## ' $(MAKEFILE_LIST) | sed 's/^.*:\([a-zA-Z_-]*\):.*## /\1\t/' | column -t -s $$'\t'

run: debug ## Run debug binary with: make run -- [args]
	./$(BIN_DEBUG) $(filter-out -- $@,$(MAKECMDGOALS))

debug: CFLAGS += -O0 -g ## Build debug binary
debug: $(BIN_DEBUG)

release: CFLAGS += -O3 -DNDEBUG -ffast-math ## Build release binary
release: $(BIN_RELEASE)

# Test targets
test: CFLAGS += -O0 -g -DTEST_BUILD ## Run all tests
test: CPPFLAGS += -Itests/include
test: $(TEST_RUNNER) $(TEST_DYLIBS)
	@echo "Running tests..."
	@./$(TEST_RUNNER) $(TEST_DYLIBS)

test-memcheck: CFLAGS += -O0 -g -DTEST_BUILD ## Run memory check with valgrind
test-memcheck: CPPFLAGS += -Itests/include
test-memcheck: $(TEST_RUNNER) $(TEST_DYLIBS)
	@echo "Running memory check..."
	@if command -v valgrind >/dev/null 2>&1; then \
		valgrind --leak-check=full --show-leak-kinds=all ./$(TEST_RUNNER) $(TEST_DYLIBS); \
	else \
		echo "Valgrind not installed."; \
	fi

# Main binaries
$(BIN_DEBUG): $(OBJ_DEBUG)
	$(CC) $^ -o $@ $(LDFLAGS)

$(BIN_RELEASE): $(OBJ_RELEASE)
	$(CC) $^ -o $@ $(LDFLAGS)

# Test runner executable
$(TEST_RUNNER): tests/src/test_runner.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) -Itests/include $(CFLAGS) $< -o $@ $(DL_LIBS)

# Test dylibs: each test .o + all source .o files (minus main)
build/test/%$(DYLIB_EXT): build/test/%.o $(SRC_OBJ_NO_MAIN)
	$(CC) $(DYLIB_FLAG) $^ -o $@ $(LDFLAGS)

# Compile test sources
build/test/%.o: tests/src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

# Compile source files
build/debug/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build/release/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(OBJ_DEBUG:.o=.d)
-include $(OBJ_RELEASE:.o=.d)

clean: ## Remove all build artifacts
	rm -rf build

test-clean: ## Remove test build artifacts
	rm -rf build/test
