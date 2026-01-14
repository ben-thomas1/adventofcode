#pragma once

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char name[256];
    bool passed;
    double time_ms;
    size_t memory_kb;
    char error_msg[512];
} test_result_t;

typedef struct {
    int total;
    int passed;
    double total_time_ms;
    size_t total_memory_kb;
    test_result_t *results;
} test_suite_t;

// Test function type
typedef void (*test_func_t)(void);

// Simple assertion macros
#define TEST_ASSERT(condition, msg) \
    do { \
        if (!(condition)) { \
            fprintf(stderr, "FAIL: %s\n", msg); \
            exit(1); \
        } \
    } while(0)

#define TEST_ASSERT_EQ(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            fprintf(stderr, "FAIL: Expected %lld, got %lld\n", \
                    (long long)(expected), (long long)(actual)); \
            exit(1); \
        } \
    } while(0)

#define TEST_ASSERT_STR_EQ(expected, actual) \
    do { \
        if (strcmp((expected), (actual)) != 0) { \
            fprintf(stderr, "FAIL: Expected \"%s\", got \"%s\"\n", \
                    (expected), (actual)); \
            exit(1); \
        } \
    } while(0)

#define TEST_ASSERT_NULL(ptr) \
    do { \
        if ((ptr) != NULL) { \
            fprintf(stderr, "FAIL: Expected NULL, got %p\n", (void*)(ptr)); \
            exit(1); \
        } \
    } while(0)

#define TEST_ASSERT_NOT_NULL(ptr) \
    do { \
        if ((ptr) == NULL) { \
            fprintf(stderr, "FAIL: Expected non-NULL, got NULL\n"); \
            exit(1); \
        } \
    } while(0)

// Test suite functions
test_suite_t* test_suite_create(void);
void test_suite_destroy(test_suite_t *suite);
void test_suite_add_test(test_suite_t *suite, const char *name, test_func_t func);
int test_suite_run(test_suite_t *suite);
void test_suite_print_results(const test_suite_t *suite);

// Utility functions
FILE* create_temp_file(const char *content);
void cleanup_temp_file(FILE *f);
int64_t run_day_part(int day, int part, const char *input_content);