#include "aoc.h"
#include <bstd/types.h>
#include "util/file.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct {
    i32 n_chars;
    i32 n_repeats;
} token_t;


i32 parse_token(char *data, size_t pos, token_t *token) {
    i32 n;
    size_t n_vals = sscanf(data + pos, "(%dx%d)%n", &token->n_chars, &token->n_repeats, &n);
    if (n_vals != 2) {
        fprintf(stderr, "Failed to parse token at position: %lu\n", pos);
        exit(EXIT_FAILURE);
    }
    return n;
}

static i64 decompressed_len(char *data, size_t start, size_t end, bool recurse) {
    i64 total = 0;
    size_t pos = start;
    token_t token;
    while (pos < end) {
        if (data[pos] == '(') {
            i32 n = parse_token(data, pos, &token);
            size_t dstart = pos + n;                  // first char of data section
            size_t dend   = dstart + token.n_chars;   // one past data section
            i64 inner = recurse
                ? decompressed_len(data, dstart, dend, true)
                : (i64)token.n_chars;
            total += (i64)token.n_repeats * inner;
            pos = dend;
        } else {
            pos++;
            total++;
        }
    }
    return total;
}

static i64 part1(FILE *input) {
    u8 *data;
    size_t len = read_file(input, &data);
    i64 result = decompressed_len((char *)data, 0, len, false);
    free(data);
    return result;
}

static i64 part2(FILE *input) {
    u8 *data;
    size_t len = read_file(input, &data);
    i64 result = decompressed_len((char *)data, 0, len, true);
    free(data);
    return result;
}

const aoc_day day09 = {
    .part1 = part1,
    .part2 = part2,
};
