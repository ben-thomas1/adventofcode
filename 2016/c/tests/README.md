# Testing Framework

This custom testing framework provides comprehensive testing capabilities for the Advent of Code 2016 C project.

## Features

### ✅ Core Testing
- Simple assertion macros for common test cases
- Test suite management with automatic discovery
- Clean pass/fail reporting with error messages

### 🧠 Memory Testing
- Memory allocation tracking during tests
- Peak memory usage reporting
- Memory leak detection capabilities

### ⚡ CPU Profiling  
- Execution time measurement for each test
- System resource usage tracking
- Performance regression detection

## Usage

### Run All Tests
```bash
make test
```

### Build Tests Only
```bash
make test-debug
```

### Test Specific Day
```bash
make test-day DAY=1
```

### Memory Check (requires Valgrind)
```bash
make test-memcheck
```

### Clean Test Build
```bash
make test-clean
```

## Test Structure

```
tests/
├── include/
│   └── test.h           # Testing framework header
├── src/
│   ├── test_runner.c    # Main test executable
│   ├── test_utils.c     # Test utilities and helpers
│   ├── test_utilities.c # Actual test implementations
│   └── days/            # Day-specific tests
└── data/                # Test data files
```

## Assertion Macros

```c
TEST_ASSERT(condition, message)           // General assertion
TEST_ASSERT_EQ(expected, actual)         // Integer equality
TEST_ASSERT_STR_EQ(expected, actual)      // String equality  
TEST_ASSERT_NULL(ptr)                     // Null pointer check
TEST_ASSERT_NOT_NULL(ptr)                // Non-null pointer check
```

## Adding New Tests

1. Create test function in `tests/src/test_utilities.c`:
```c
void test_new_feature(void) {
    // Test setup
    TEST_ASSERT_EQ(expected, actual);
    printf("  New feature test passed\n");
}
```

2. Add to test runner in `tests/src/test_runner.c`:
```c
void test_new_feature(void);  // Prototype declaration
// ...
test_suite_add_test(suite, "New Feature", test_new_feature);
```

3. Rebuild and run:
```bash
make test-debug && make test
```

## Memory Testing

The framework includes basic memory tracking:
- Allocation counting
- Peak memory usage
- Memory leak detection

For advanced memory testing, use Valgrind:
```bash
make test-memcheck
```

## CPU Profiling

Each test tracks:
- Execution time in milliseconds
- Memory usage in kilobytes
- System resource consumption

Results are displayed in the test summary.

## Test Data

Use `create_temp_file()` for temporary test files:
```c
FILE *test_input = create_temp_file("test data\n");
int64_t result = run_day_part(1, 1, "1\n2\n3\n");
cleanup_temp_file(test_input);
```