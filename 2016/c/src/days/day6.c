#include "aoc.h"
#include <bstd/types.h>

#include <stdint.h>
#include <stdlib.h>



static int64_t part1(FILE *input) {
    i16 counts[8][26] = { 0 };
    u8 buf[9];
    while (fread(buf, 9, 1, input) != 0) {
        for (i32 i = 0; i < 8; i++) {
            counts[i][buf[i] - 'a']++;
        }
    }
    
    for (i32 i = 0; i < 8; i++) {
        i8 max_idx;
        i16 max_val = INT16_MIN;
        for (i32 j = 0; j < 26; j++) {
            if (counts[i][j] > max_val) {
                max_val = counts[i][j];
                max_idx = j;
            }
        }
        printf("%c", 'a' + max_idx);
    }
    printf("\n");
    return -1;
}

static int64_t part2(FILE *input) {
    i16 counts[8][26] = { 0 };
    u8 buf[9];
    while (fread(buf, 9, 1, input) != 0) {
        for (i32 i = 0; i < 8; i++) {
            counts[i][buf[i] - 'a']++;
        }
    }
    
    for (i32 i = 0; i < 8; i++) {
        i8 min_idx;
        i16 min_val = INT16_MAX;
        for (i32 j = 0; j < 26; j++) {
            if (counts[i][j] < min_val) {
                min_val = counts[i][j];
                min_idx = j;
            }
        }
        printf("%c", 'a' + min_idx);
    }
    printf("\n");
    return -1;
}

const aoc_day day06 = {
    .part1 = part1,
    .part2 = part2,
};
