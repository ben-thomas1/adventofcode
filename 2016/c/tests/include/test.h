#pragma once

#include <setjmp.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    int pass;
    int fail;
    jmp_buf jmp;
    int _saved_stdout;
    int _saved_stderr;
    FILE *_capture;
} test_ctx_t;

typedef void (*test_entry_fn)(test_ctx_t *ctx);

static inline void _test_capture_start(test_ctx_t *ctx) {
    fflush(stdout);
    fflush(stderr);
    ctx->_saved_stdout = dup(STDOUT_FILENO);
    ctx->_saved_stderr = dup(STDERR_FILENO);
    ctx->_capture = tmpfile();
    int fd = fileno(ctx->_capture);
    dup2(fd, STDOUT_FILENO);
    dup2(fd, STDERR_FILENO);
}

static inline void _test_capture_stop(test_ctx_t *ctx, int replay) {
    fflush(stdout);
    fflush(stderr);
    dup2(ctx->_saved_stdout, STDOUT_FILENO);
    dup2(ctx->_saved_stderr, STDERR_FILENO);
    close(ctx->_saved_stdout);
    close(ctx->_saved_stderr);
    if (replay) {
        rewind(ctx->_capture);
        char buf[512];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), ctx->_capture)) > 0)
            fwrite(buf, 1, n, stdout);
    }
    fclose(ctx->_capture);
}

#define TEST_SECTION(name) printf("\n--- %s ---\n", name)

#define TEST_BEGIN(name) do { \
    printf("  %-50s ", name); \
    _test_capture_start(ctx); \
    if (setjmp(ctx->jmp) == 0) {

#define TEST_END() \
        _test_capture_stop(ctx, 0); \
        ctx->pass++; \
        printf("pass\n"); \
    } else { \
        _test_capture_stop(ctx, 1); \
        ctx->fail++; \
    } \
} while(0)

#define TEST_SUMMARY() do { \
    int _total = ctx->pass + ctx->fail; \
    printf("\n%d passed, %d failed, %d total\n", ctx->pass, ctx->fail, _total); \
} while(0)

#define TEST_ASSERT(cond, msg) do { \
    if (!(cond)) { \
        printf("FAIL: %s (%s:%d)\n", msg, __FILE__, __LINE__); \
        longjmp(ctx->jmp, 1); \
    } \
} while(0)

#define TEST_ASSERT_EQ(expected, actual) do { \
    long long _exp = (long long)(expected); \
    long long _act = (long long)(actual); \
    if (_exp != _act) { \
        printf("FAIL: expected %lld, got %lld (%s:%d)\n", _exp, _act, __FILE__, __LINE__); \
        longjmp(ctx->jmp, 1); \
    } \
} while(0)

#define TEST_ASSERT_STR_EQ(expected, actual) do { \
    if (strcmp((expected), (actual)) != 0) { \
        printf("FAIL: expected \"%s\", got \"%s\" (%s:%d)\n", \
               (expected), (actual), __FILE__, __LINE__); \
        longjmp(ctx->jmp, 1); \
    } \
} while(0)

#define TEST_ASSERT_NULL(ptr) do { \
    if ((ptr) != NULL) { \
        printf("FAIL: expected NULL (%s:%d)\n", __FILE__, __LINE__); \
        longjmp(ctx->jmp, 1); \
    } \
} while(0)

#define TEST_ASSERT_NOT_NULL(ptr) do { \
    if ((ptr) == NULL) { \
        printf("FAIL: expected non-NULL (%s:%d)\n", __FILE__, __LINE__); \
        longjmp(ctx->jmp, 1); \
    } \
} while(0)

#define RUN_TESTS void run_tests(test_ctx_t *ctx)
