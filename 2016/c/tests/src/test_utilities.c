#define _GNU_SOURCE
#include "test.h"
#include "days.h"
#include "aoc.h"

#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

static FILE* create_temp_file(const char *content) {
    char path[] = "/tmp/aoc_test_XXXXXX";
    int fd = mkstemp(path);
    if (fd == -1) return NULL;
    if (write(fd, content, strlen(content)) == -1) {
        close(fd);
        unlink(path);
        return NULL;
    }
    close(fd);
    return fopen(path, "r");
}

static int64_t run_day_part(int day, int part, const char *input) {
    const aoc_day *d = get_day(day);
    if (!d) return -1;
    FILE *f = create_temp_file(input);
    if (!f) return -1;
    int64_t result = (part == 1) ? d->part1(f) : d->part2(f);
    fclose(f);
    return result;
}

RUN_TESTS {
    TEST_SECTION("days");

    TEST_BEGIN("day01 part1 - R2 L3");
    int64_t r1 = run_day_part(1, 1, "R2, L3");
    TEST_ASSERT_EQ(5, r1);
    TEST_END();

    TEST_BEGIN("day01 part1 - R2 R2 R2");
    int64_t r2 = run_day_part(1, 1, "R2, R2, R2");
    TEST_ASSERT_EQ(2, r2);
    TEST_END();

    TEST_BEGIN("day01 part1 - R5 L5 R5 R3");
    int64_t r3 = run_day_part(1, 1, "R5, L5, R5, R3");
    TEST_ASSERT_EQ(12, r3);
    TEST_END();

    TEST_BEGIN("day01 part2 - R8 R4 R4 R8");
    int64_t r4 = run_day_part(1, 2, "R8, R4, R4, R8");
    TEST_ASSERT_EQ(4, r4);
    TEST_END();
}
