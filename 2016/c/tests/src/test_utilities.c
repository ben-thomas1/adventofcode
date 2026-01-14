#include "test.h"
#include "../../include/util/file.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>




// Day tests
void test_day01_part1(void) {
    int64_t result = run_day_part(1, 1, "1\n2\n3\n");
    TEST_ASSERT_EQ(6, result);
    printf("  Day 01 Part 1 test passed\n");
}

void test_day01_part2(void) {
    int64_t result = run_day_part(1, 2, "1\n2\n3\n");
    TEST_ASSERT_EQ(6, result);
    printf("  Day 01 Part 2 test passed\n");
}
