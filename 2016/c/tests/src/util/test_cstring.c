#include "test.h"
#include "util/cstring.h"
#include <string.h>

// Test: cstring_from_ptr basic functionality
void test_cstring_from_ptr_basic(void) {
    char *test_str = "Hello, World!";
    cstring_t cs = cstring_from_ptr(test_str);

    TEST_ASSERT_EQ(13, cs.len);
    TEST_ASSERT_EQ(14, cs.cap);
    TEST_ASSERT_NOT_NULL(cs.data);
    TEST_ASSERT(cs.data == test_str, "Should point to original string");
}

// Test: cstring_from_ptr with NULL
void test_cstring_from_ptr_null(void) {
    cstring_t cs = cstring_from_ptr(NULL);

    TEST_ASSERT_EQ(0, cs.len);
    TEST_ASSERT_EQ(0, cs.cap);
    TEST_ASSERT_NULL(cs.data);
}

// Test: cstring_from_ptr with empty string
void test_cstring_from_ptr_empty(void) {
    char *empty = "";
    cstring_t cs = cstring_from_ptr(empty);

    TEST_ASSERT_EQ(0, cs.len);
    TEST_ASSERT_EQ(1, cs.cap);
    TEST_ASSERT_NOT_NULL(cs.data);
}

// Test: CSTRING basic functionality
void test_CSTRING_basic(void) {
    char *test_str = "Hello";
    cstring_t cs = CSTRING(test_str);

    TEST_ASSERT_EQ(5, cs.len);
    TEST_ASSERT_EQ(6, cs.cap);
    TEST_ASSERT_NOT_NULL(cs.data);
    TEST_ASSERT(cs.data != test_str, "Should allocate new memory");
    TEST_ASSERT_STR_EQ(test_str, cs.data);

    cstring_free(&cs);
}

// Test: CSTRING with NULL
void test_CSTRING_null(void) {
    cstring_t cs = CSTRING(NULL);

    TEST_ASSERT_EQ(0, cs.len);
    TEST_ASSERT_EQ(0, cs.cap);
    TEST_ASSERT_NULL(cs.data);
}

// Test: CSTRING with empty string
void test_CSTRING_empty(void) {
    char *empty = "";
    cstring_t cs = CSTRING(empty);

    TEST_ASSERT_EQ(0, cs.len);
    TEST_ASSERT_EQ(1, cs.cap);
    TEST_ASSERT_NOT_NULL(cs.data);
    TEST_ASSERT_STR_EQ("", cs.data);

    cstring_free(&cs);
}

// Test: cstring_push_char basic
void test_cstring_push_char_basic(void) {
    cstring_t cs = {.data = NULL, .len = 0, .cap = 0};

    TEST_ASSERT(cstring_push_char(&cs, 'H'), "Should succeed");
    TEST_ASSERT_EQ(1, cs.len);
    TEST_ASSERT(cs.cap >= 1, "Should have capacity");
    TEST_ASSERT_EQ('H', cs.data[0]);

    cstring_free(&cs);
}

// Test: cstring_push_char multiple chars
void test_cstring_push_char_multiple(void) {
    cstring_t cs = {.data = NULL, .len = 0, .cap = 0};
    char *expected = "Hello";

    for (size_t i = 0; i < strlen(expected); i++) {
        TEST_ASSERT(cstring_push_char(&cs, expected[i]), "Push should succeed");
    }

    TEST_ASSERT_EQ(5, cs.len);
    for (size_t i = 0; i < cs.len; i++) {
        TEST_ASSERT_EQ(expected[i], cs.data[i]);
    }

    cstring_free(&cs);
}

// Test: cstring_push_char with NULL
void test_cstring_push_char_null(void) {
    int result = cstring_push_char(NULL, 'A');
    TEST_ASSERT_EQ(0, result);
}

// Test: cstring_push_str basic
void test_cstring_push_str_basic(void) {
    cstring_t cs = {.data = NULL, .len = 0, .cap = 0};
    cstr_t str = {.data = "Hello", .len = 5};

    TEST_ASSERT(cstring_push_str(&cs, &str), "Should succeed");
    TEST_ASSERT_EQ(5, cs.len);
    TEST_ASSERT(cs.cap >= 5, "Should have capacity");

    for (size_t i = 0; i < str.len; i++) {
        TEST_ASSERT_EQ(str.data[i], cs.data[i]);
    }

    cstring_free(&cs);
}

// Test: cstring_push_str multiple times
void test_cstring_push_str_multiple(void) {
    cstring_t cs = {.data = NULL, .len = 0, .cap = 0};
    cstr_t str1 = {.data = "Hello", .len = 5};
    cstr_t str2 = {.data = " ", .len = 1};
    cstr_t str3 = {.data = "World", .len = 5};

    TEST_ASSERT(cstring_push_str(&cs, &str1), "First push should succeed");
    TEST_ASSERT(cstring_push_str(&cs, &str2), "Second push should succeed");
    TEST_ASSERT(cstring_push_str(&cs, &str3), "Third push should succeed");

    TEST_ASSERT_EQ(11, cs.len);

    char expected[] = "Hello World";
    for (size_t i = 0; i < cs.len; i++) {
        TEST_ASSERT_EQ(expected[i], cs.data[i]);
    }

    cstring_free(&cs);
}

// Test: cstring_push_str with NULL
void test_cstring_push_str_null(void) {
    cstring_t cs = {.data = NULL, .len = 0, .cap = 0};
    cstr_t str = {.data = "Test", .len = 4};

    TEST_ASSERT_EQ(0, cstring_push_str(NULL, &str));
    TEST_ASSERT_EQ(0, cstring_push_str(&cs, NULL));
}

// Test: next_whitespace_token basic
void test_next_whitespace_token_basic(void) {
    char *data = "Hello World";
    cstr_t str = {.data = data, .len = 11};

    cstr_t token = next_whitespace_token(&str);

    TEST_ASSERT_NOT_NULL(token.data);
    TEST_ASSERT_EQ(5, token.len);
    TEST_ASSERT(token.data == data, "Should point to start");
}

// Test: next_whitespace_token with leading whitespace
void test_next_whitespace_token_leading_whitespace(void) {
    char *data = "   Hello";
    cstr_t str = {.data = data, .len = 8};

    cstr_t token = next_whitespace_token(&str);

    TEST_ASSERT_NOT_NULL(token.data);
    TEST_ASSERT_EQ(5, token.len);
    TEST_ASSERT(token.data == data + 3, "Should skip whitespace");
}

// Test: next_whitespace_token with tabs and newlines
void test_next_whitespace_token_mixed_whitespace(void) {
    char *data = "\t\n  Test\t";
    cstr_t str = {.data = data, .len = 9};

    cstr_t token = next_whitespace_token(&str);

    TEST_ASSERT_NOT_NULL(token.data);
    TEST_ASSERT_EQ(4, token.len);

    // Verify the token is "Test"
    for (int i = 0; i < 4; i++) {
        TEST_ASSERT_EQ("Test"[i], token.data[i]);
    }
}

// Test: next_whitespace_token with only whitespace
void test_next_whitespace_token_only_whitespace(void) {
    char *data = "   \t\n  ";
    cstr_t str = {.data = data, .len = 7};

    cstr_t token = next_whitespace_token(&str);

    TEST_ASSERT_NULL(token.data);
    TEST_ASSERT_EQ(0, token.len);
}

// Test: next_whitespace_token with empty string
void test_next_whitespace_token_empty(void) {
    char *data = "";
    cstr_t str = {.data = data, .len = 0};

    cstr_t token = next_whitespace_token(&str);

    TEST_ASSERT_NULL(token.data);
    TEST_ASSERT_EQ(0, token.len);
}

// Test: next_whitespace_token with NULL
void test_next_whitespace_token_null(void) {
    cstr_t token = next_whitespace_token(NULL);

    TEST_ASSERT_NULL(token.data);
    TEST_ASSERT_EQ(0, token.len);
}

// Test: next_whitespace_token no trailing whitespace
void test_next_whitespace_token_no_trailing(void) {
    char *data = "Test";
    cstr_t str = {.data = data, .len = 4};

    cstr_t token = next_whitespace_token(&str);

    TEST_ASSERT_NOT_NULL(token.data);
    TEST_ASSERT_EQ(4, token.len);
}

// Test: cstring_to_cstr basic
void test_cstring_to_cstr_basic(void) {
    cstring_t cs = CSTRING("Hello");
    cstr_t str = cstring_to_cstr(&cs);

    TEST_ASSERT_EQ(cs.len, str.len);
    TEST_ASSERT(cs.data == str.data, "Should point to same data");

    cstring_free(&cs);
}

// Test: cstring_to_cstr with NULL
void test_cstring_to_cstr_null(void) {
    cstr_t str = cstring_to_cstr(NULL);

    TEST_ASSERT_NULL(str.data);
    TEST_ASSERT_EQ(0, str.len);
}

// Test: cstring_free basic
void test_cstring_free_basic(void) {
    cstring_t cs = CSTRING("Test");
    cstring_free(&cs);

    TEST_ASSERT_EQ(0, cs.len);
    TEST_ASSERT_EQ(0, cs.cap);
}

// Test: cstring_extend
void test_cstring_extend_basic(void) {
    cstring_t cs = CSTRING("Hello");

    TEST_ASSERT(cstring_extend(&cs, 100), "Should succeed");
    TEST_ASSERT_EQ(100, cs.cap);
    TEST_ASSERT_EQ(5, cs.len);

    // Data should still be intact
    TEST_ASSERT_STR_EQ("Hello", cs.data);

    cstring_free(&cs);
}

// Test: cstring_extend with zero
void test_cstring_extend_zero(void) {
    cstring_t cs = CSTRING("Test");

    TEST_ASSERT(cstring_extend(&cs, 0), "Should succeed with default size");
    TEST_ASSERT(cs.cap >= 1, "Should have some capacity");

    cstring_free(&cs);
}

// Test: cstring_extend with NULL
void test_cstring_extend_null(void) {
    int result = cstring_extend(NULL, 10);
    TEST_ASSERT_EQ(0, result);
}

// Test: Large string operations
void test_large_string_operations(void) {
    cstring_t cs = {.data = NULL, .len = 0, .cap = 0};

    // Push 1000 characters
    for (int i = 0; i < 1000; i++) {
        TEST_ASSERT(cstring_push_char(&cs, 'A' + (i % 26)), "Should handle large strings");
    }

    TEST_ASSERT_EQ(1000, cs.len);
    TEST_ASSERT(cs.cap >= 1000, "Should have sufficient capacity");

    cstring_free(&cs);
}
