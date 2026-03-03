#include "test.h"
#include "util/cstring.h"

RUN_TESTS {
    TEST_SECTION("cstring");

    TEST_BEGIN("cstring_from_ptr basic");
    char *test_str = "Hello, World!";
    cstring_t cs = cstring_from_ptr(test_str);
    TEST_ASSERT_EQ(13, cs.len);
    TEST_ASSERT_EQ(14, cs.cap);
    TEST_ASSERT_NOT_NULL(cs.data);
    TEST_ASSERT(cs.data == test_str, "Should point to original string");
    TEST_END();

    TEST_BEGIN("cstring_from_ptr NULL");
    cstring_t cs_null = cstring_from_ptr(NULL);
    TEST_ASSERT_EQ(0, cs_null.len);
    TEST_ASSERT_EQ(0, cs_null.cap);
    TEST_ASSERT_NULL(cs_null.data);
    TEST_END();

    TEST_BEGIN("cstring_from_ptr empty");
    char *empty = "";
    cstring_t cs_empty = cstring_from_ptr(empty);
    TEST_ASSERT_EQ(0, cs_empty.len);
    TEST_ASSERT_EQ(1, cs_empty.cap);
    TEST_ASSERT_NOT_NULL(cs_empty.data);
    TEST_END();

    TEST_BEGIN("CSTRING basic");
    char *hello = "Hello";
    cstring_t cs2 = CSTRING(hello);
    TEST_ASSERT_EQ(5, cs2.len);
    TEST_ASSERT_EQ(6, cs2.cap);
    TEST_ASSERT_NOT_NULL(cs2.data);
    TEST_ASSERT(cs2.data != hello, "Should allocate new memory");
    TEST_ASSERT_STR_EQ(hello, cs2.data);
    cstring_free(&cs2);
    TEST_END();

    TEST_BEGIN("CSTRING NULL");
    cstring_t cs3 = CSTRING(NULL);
    TEST_ASSERT_EQ(0, cs3.len);
    TEST_ASSERT_EQ(0, cs3.cap);
    TEST_ASSERT_NULL(cs3.data);
    TEST_END();

    TEST_BEGIN("CSTRING empty");
    char *e = "";
    cstring_t cs4 = CSTRING(e);
    TEST_ASSERT_EQ(0, cs4.len);
    TEST_ASSERT_EQ(1, cs4.cap);
    TEST_ASSERT_NOT_NULL(cs4.data);
    TEST_ASSERT_STR_EQ("", cs4.data);
    cstring_free(&cs4);
    TEST_END();

    TEST_BEGIN("cstring_push_char basic");
    cstring_t cs5 = {.data = NULL, .len = 0, .cap = 0};
    TEST_ASSERT(cstring_push_char(&cs5, 'H'), "Should succeed");
    TEST_ASSERT_EQ(1, cs5.len);
    TEST_ASSERT(cs5.cap >= 1, "Should have capacity");
    TEST_ASSERT_EQ('H', cs5.data[0]);
    cstring_free(&cs5);
    TEST_END();

    TEST_BEGIN("cstring_push_char multiple");
    cstring_t cs6 = {.data = NULL, .len = 0, .cap = 0};
    char *expected = "Hello";
    for (size_t i = 0; i < strlen(expected); i++) {
        TEST_ASSERT(cstring_push_char(&cs6, expected[i]), "Push should succeed");
    }
    TEST_ASSERT_EQ(5, cs6.len);
    for (size_t i = 0; i < cs6.len; i++) {
        TEST_ASSERT_EQ(expected[i], cs6.data[i]);
    }
    cstring_free(&cs6);
    TEST_END();

    TEST_BEGIN("cstring_push_char NULL");
    int result = cstring_push_char(NULL, 'A');
    TEST_ASSERT_EQ(0, result);
    TEST_END();

    TEST_BEGIN("cstring_push_str basic");
    cstring_t cs7 = {.data = NULL, .len = 0, .cap = 0};
    cstr_t str = {.data = "Hello", .len = 5};
    TEST_ASSERT(cstring_push_str(&cs7, &str), "Should succeed");
    TEST_ASSERT_EQ(5, cs7.len);
    TEST_ASSERT(cs7.cap >= 5, "Should have capacity");
    for (size_t i = 0; i < str.len; i++) {
        TEST_ASSERT_EQ(str.data[i], cs7.data[i]);
    }
    cstring_free(&cs7);
    TEST_END();

    TEST_BEGIN("cstring_push_str multiple");
    cstring_t cs8 = {.data = NULL, .len = 0, .cap = 0};
    cstr_t str1 = {.data = "Hello", .len = 5};
    cstr_t str2 = {.data = " ", .len = 1};
    cstr_t str3 = {.data = "World", .len = 5};
    TEST_ASSERT(cstring_push_str(&cs8, &str1), "First push should succeed");
    TEST_ASSERT(cstring_push_str(&cs8, &str2), "Second push should succeed");
    TEST_ASSERT(cstring_push_str(&cs8, &str3), "Third push should succeed");
    TEST_ASSERT_EQ(11, cs8.len);
    char exp[] = "Hello World";
    for (size_t i = 0; i < cs8.len; i++) {
        TEST_ASSERT_EQ(exp[i], cs8.data[i]);
    }
    cstring_free(&cs8);
    TEST_END();

    TEST_BEGIN("cstring_push_str NULL");
    cstring_t cs9 = {.data = NULL, .len = 0, .cap = 0};
    cstr_t str4 = {.data = "Test", .len = 4};
    TEST_ASSERT_EQ(0, cstring_push_str(NULL, &str4));
    TEST_ASSERT_EQ(0, cstring_push_str(&cs9, NULL));
    TEST_END();

    TEST_BEGIN("next_whitespace_token basic");
    char *data = "Hello World";
    cstr_t s = {.data = data, .len = 11};
    cstr_t token = next_whitespace_token(&s);
    TEST_ASSERT_NOT_NULL(token.data);
    TEST_ASSERT_EQ(5, token.len);
    TEST_ASSERT(token.data == data, "Should point to start");
    TEST_END();

    TEST_BEGIN("next_whitespace_token leading ws");
    char *data2 = "   Hello";
    cstr_t s2 = {.data = data2, .len = 8};
    cstr_t token2 = next_whitespace_token(&s2);
    TEST_ASSERT_NOT_NULL(token2.data);
    TEST_ASSERT_EQ(5, token2.len);
    TEST_ASSERT(token2.data == data2 + 3, "Should skip whitespace");
    TEST_END();

    TEST_BEGIN("next_whitespace_token mixed ws");
    char *data3 = "\t\n  Test\t";
    cstr_t s3 = {.data = data3, .len = 9};
    cstr_t token3 = next_whitespace_token(&s3);
    TEST_ASSERT_NOT_NULL(token3.data);
    TEST_ASSERT_EQ(4, token3.len);
    for (int i = 0; i < 4; i++) {
        TEST_ASSERT_EQ("Test"[i], token3.data[i]);
    }
    TEST_END();

    TEST_BEGIN("next_whitespace_token only ws");
    char *data4 = "   \t\n  ";
    cstr_t s4 = {.data = data4, .len = 7};
    cstr_t token4 = next_whitespace_token(&s4);
    TEST_ASSERT_NULL(token4.data);
    TEST_ASSERT_EQ(0, token4.len);
    TEST_END();

    TEST_BEGIN("next_whitespace_token empty");
    char *data5 = "";
    cstr_t s5 = {.data = data5, .len = 0};
    cstr_t token5 = next_whitespace_token(&s5);
    TEST_ASSERT_NULL(token5.data);
    TEST_ASSERT_EQ(0, token5.len);
    TEST_END();

    TEST_BEGIN("next_whitespace_token NULL");
    cstr_t token6 = next_whitespace_token(NULL);
    TEST_ASSERT_NULL(token6.data);
    TEST_ASSERT_EQ(0, token6.len);
    TEST_END();

    TEST_BEGIN("next_whitespace_token no trailing");
    char *data6 = "Test";
    cstr_t s6 = {.data = data6, .len = 4};
    cstr_t token7 = next_whitespace_token(&s6);
    TEST_ASSERT_NOT_NULL(token7.data);
    TEST_ASSERT_EQ(4, token7.len);
    TEST_END();

    TEST_BEGIN("cstring_to_cstr basic");
    cstring_t cs10 = CSTRING("Hello");
    cstr_t str5 = cstring_to_cstr(&cs10);
    TEST_ASSERT_EQ(cs10.len, str5.len);
    TEST_ASSERT(cs10.data == str5.data, "Should point to same data");
    cstring_free(&cs10);
    TEST_END();

    TEST_BEGIN("cstring_to_cstr NULL");
    cstr_t str6 = cstring_to_cstr(NULL);
    TEST_ASSERT_NULL(str6.data);
    TEST_ASSERT_EQ(0, str6.len);
    TEST_END();

    TEST_BEGIN("cstring_free basic");
    cstring_t cs11 = CSTRING("Test");
    cstring_free(&cs11);
    TEST_ASSERT_EQ(0, cs11.len);
    TEST_ASSERT_EQ(0, cs11.cap);
    TEST_END();

    TEST_BEGIN("cstring_extend basic");
    cstring_t cs12 = CSTRING("Hello");
    TEST_ASSERT(cstring_extend(&cs12, 100), "Should succeed");
    TEST_ASSERT_EQ(100, cs12.cap);
    TEST_ASSERT_EQ(5, cs12.len);
    TEST_ASSERT_STR_EQ("Hello", cs12.data);
    cstring_free(&cs12);
    TEST_END();

    TEST_BEGIN("cstring_extend zero");
    cstring_t cs13 = CSTRING("Test");
    TEST_ASSERT(cstring_extend(&cs13, 0), "Should succeed with default size");
    TEST_ASSERT(cs13.cap >= 1, "Should have some capacity");
    cstring_free(&cs13);
    TEST_END();

    TEST_BEGIN("cstring_extend NULL");
    int r = cstring_extend(NULL, 10);
    TEST_ASSERT_EQ(0, r);
    TEST_END();

    TEST_BEGIN("large string operations");
    cstring_t cs14 = {.data = NULL, .len = 0, .cap = 0};
    for (int i = 0; i < 1000; i++) {
        TEST_ASSERT(cstring_push_char(&cs14, 'A' + (i % 26)), "Should handle large strings");
    }
    TEST_ASSERT_EQ(1000, cs14.len);
    TEST_ASSERT(cs14.cap >= 1000, "Should have sufficient capacity");
    cstring_free(&cs14);
    TEST_END();
}
