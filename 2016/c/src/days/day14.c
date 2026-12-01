#include "aoc.h"
#include <bstd/types.h>
#include <bstd/hash/md5.h>
#include <bstd/fmt/fmt.h>

#include <bstd/da/da_std.h>
#define B_DA_TYPES(X) B_DA_STD_TYPES(X)
#include <bstd/da/da_dispatch.h>

#include <bstd/hmap/hmap_std.h>
#define B_HMAP_TYPES(X) B_HMAP_STD_TYPES(X)
#include <bstd/hmap/hmap_dispatch.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>


#define TARGET_COUNT 64


static i8 encode_hex(char alnum) {
    if (alnum >= 'a' && alnum <= 'z') {
        return alnum - 'a';
    } else {
        return alnum - '0' + 26;
    }
}


static void check_threes(char *hex, b_da_i8_t *threes) {
    for (size_t i = 0; i < 16 - 2; i++) {
        if (hex[i] == hex[i+1] && hex[i] == hex[i+2]) {
            b_da_append(threes, encode_hex(hex[i]));
            return;
        }
    }
    b_da_append(threes, -1);
}

static void check_fives(char *hex, b_da_u32_t fives[36]) {
    for (size_t i = 0; i < 16 - 5; i++) {
        if (
            hex[i] == hex[i+1] &&
            hex[i] == hex[i+2] &&
            hex[i] == hex[i+3] &&
            hex[i] == hex[i+4]
        ) {
            b_da_append(&fives[i], (u32)i);
        }
    }
}

static void add_new_hash(char* key, size_t idx, b_da_i8_t *threes, b_da_u32_t fives[36]) {
    u8 digest[16];
    char hex[16];
    b_md5_buffer((u8 *)key, strlen(key), digest);
    b_fmt_hex(digest, 16, hex);
    check_threes(hex, threes);
    assert(threes->len == idx);
    check_fives(hex, fives);
}


static i64 part1(FILE *input) {
    char *line = malloc(16 * sizeof(char));
    char *idx_ptr = line + 8;
    fscanf(input, "%8s", line);

    b_da_u64_t threes;
    b_da_init(&threes, 1024);

    b_da_u32_t fives[36];
    for (i32 i = 0; i < 36; i++) {
        b_da_init(&fives[i], 16);
    }

    // seed 1k + 1
    for (i32 i = 0; i < 1001; i++) {
        sprintf(idx_ptr, "%d", i);
        add_new_hash(line, i, &threes, fives);
    }

    // iterate forward:
    // - Add new hash
    // - update 3s & 5s
    // - check 3s vs 5s
    // - check counter
    i32 count = 0;
    i32 i = 1001;
    while (count < 64) {
        sprintf(idx_ptr, "%d", i);
        add_new_hash(line, i, &threes, fives);
        for (i32 ii = 0; i < 36; i++) {
            if ((threes.base[i] >> ii) & 1) {
                for (i32 jj = 0; jj < fives[ii].len; jj++) {
                    if (fives[ii].base[jj] == ii) {
                        count++;
                        goto cont;
                    }
                }
            }
        }
        cont:
    }
    free(line);
    return i;
}

static i64 part2(FILE *input) {
    (void)input;
    return -1;
}


const aoc_day day14 = {
    .part1 = part1,
    .part2 = part2,
};
