#include "days.h"
#include "test.h"

static int64_t run_day_part(int part, const char *input) {
    const aoc_day *day = get_day(1);
    FILE *file = tmpfile();
    if (file == NULL) {
        return -1;
    }

    int64_t result = -1;
    if (day != NULL && fputs(input, file) >= 0 && fseek(file, 0, SEEK_SET) == 0) {
        result = part == 1 ? day->part1(file) : day->part2(file);
    }
    fclose(file);
    return result;
}
RUN_TESTS {
    TEST_SECTION("Day 1");

    TEST_BEGIN("day01 part1 - R2 L3");
    int64_t r1 = run_day_part(1, "R2, L3");
    TEST_ASSERT_EQ(5, r1);
    TEST_END();

    TEST_BEGIN("day01 part1 - R2 R2 R2");
    int64_t r2 = run_day_part(1, "R2, R2, R2");
    TEST_ASSERT_EQ(2, r2);
    TEST_END();

    TEST_BEGIN("day01 part1 - R5 L5 R5 R3");
    int64_t r3 = run_day_part(1, "R5, L5, R5, R3");
    TEST_ASSERT_EQ(12, r3);
    TEST_END();

    TEST_BEGIN("day01 part2 - R8 R4 R4 R8");
    int64_t r4 = run_day_part(2, "R8, R4, R4, R8");
    TEST_ASSERT_EQ(4, r4);
    TEST_END();
}
