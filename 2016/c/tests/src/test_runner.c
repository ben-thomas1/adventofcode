#include "test.h"
#include <stdlib.h>
#include <stdio.h>

// Test function prototypes - Days
void test_day01_part1(void);
void test_day01_part2(void);

// Test function prototypes - cstring module
void test_cstring_from_ptr_basic(void);
void test_cstring_from_ptr_null(void);
void test_cstring_from_ptr_empty(void);
void test_CSTRING_basic(void);
void test_CSTRING_null(void);
void test_CSTRING_empty(void);
void test_cstring_push_char_basic(void);
void test_cstring_push_char_multiple(void);
void test_cstring_push_char_null(void);
void test_cstring_push_str_basic(void);
void test_cstring_push_str_multiple(void);
void test_cstring_push_str_null(void);
void test_next_whitespace_token_basic(void);
void test_next_whitespace_token_leading_whitespace(void);
void test_next_whitespace_token_mixed_whitespace(void);
void test_next_whitespace_token_only_whitespace(void);
void test_next_whitespace_token_empty(void);
void test_next_whitespace_token_null(void);
void test_next_whitespace_token_no_trailing(void);
void test_cstring_to_cstr_basic(void);
void test_cstring_to_cstr_null(void);
void test_cstring_free_basic(void);
void test_cstring_extend_basic(void);
void test_cstring_extend_zero(void);
void test_cstring_extend_null(void);
void test_large_string_operations(void);

int main(void) {
    printf("Advent of Code 2016 Test Suite\n");
    printf("===============================\n");

    // Create test suite
    test_suite_t *suite = test_suite_create();
    if (!suite) {
        fprintf(stderr, "Failed to create test suite\n");
        return 1;
    }

    // Add cstring tests
    printf("\n--- cstring Module Tests ---\n");
    test_suite_add_test(suite, "cstring_from_ptr basic", test_cstring_from_ptr_basic);
    test_suite_add_test(suite, "cstring_from_ptr NULL", test_cstring_from_ptr_null);
    test_suite_add_test(suite, "cstring_from_ptr empty", test_cstring_from_ptr_empty);
    test_suite_add_test(suite, "CSTRING basic", test_CSTRING_basic);
    test_suite_add_test(suite, "CSTRING NULL", test_CSTRING_null);
    test_suite_add_test(suite, "CSTRING empty", test_CSTRING_empty);
    test_suite_add_test(suite, "cstring_push_char basic", test_cstring_push_char_basic);
    test_suite_add_test(suite, "cstring_push_char multiple", test_cstring_push_char_multiple);
    test_suite_add_test(suite, "cstring_push_char NULL", test_cstring_push_char_null);
    test_suite_add_test(suite, "cstring_push_str basic", test_cstring_push_str_basic);
    test_suite_add_test(suite, "cstring_push_str multiple", test_cstring_push_str_multiple);
    test_suite_add_test(suite, "cstring_push_str NULL", test_cstring_push_str_null);
    test_suite_add_test(suite, "next_whitespace_token basic", test_next_whitespace_token_basic);
    test_suite_add_test(suite, "next_whitespace_token leading ws", test_next_whitespace_token_leading_whitespace);
    test_suite_add_test(suite, "next_whitespace_token mixed ws", test_next_whitespace_token_mixed_whitespace);
    test_suite_add_test(suite, "next_whitespace_token only ws", test_next_whitespace_token_only_whitespace);
    test_suite_add_test(suite, "next_whitespace_token empty", test_next_whitespace_token_empty);
    test_suite_add_test(suite, "next_whitespace_token NULL", test_next_whitespace_token_null);
    test_suite_add_test(suite, "next_whitespace_token no trailing", test_next_whitespace_token_no_trailing);
    test_suite_add_test(suite, "cstring_to_cstr basic", test_cstring_to_cstr_basic);
    test_suite_add_test(suite, "cstring_to_cstr NULL", test_cstring_to_cstr_null);
    test_suite_add_test(suite, "cstring_free basic", test_cstring_free_basic);
    test_suite_add_test(suite, "cstring_extend basic", test_cstring_extend_basic);
    test_suite_add_test(suite, "cstring_extend zero", test_cstring_extend_zero);
    test_suite_add_test(suite, "cstring_extend NULL", test_cstring_extend_null);
    test_suite_add_test(suite, "large string operations", test_large_string_operations);

    // Add day tests
    printf("\n--- Day Tests ---\n");
    test_suite_add_test(suite, "Day 01 Part 1", test_day01_part1);
    test_suite_add_test(suite, "Day 01 Part 2", test_day01_part2);

    // Run all tests
    int result = test_suite_run(suite);

    // Print results
    test_suite_print_results(suite);

    // Cleanup
    test_suite_destroy(suite);

    return result ? 0 : 1;
}
