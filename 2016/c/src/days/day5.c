#include "aoc.h"

#include <bstd/hash/md5.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define CHUNK_SIZE  64

// BSTD MISSING: bstd removed md5_print (no b_md5_print). Local debug helper.
static void md5_print(uint32_t hash[4]) {
    for (int i = 0; i < 16; i++) {
        printf("%02x", ((uint8_t *)hash)[i]);
    }
}

int8_t begins_n_zeros(uint32_t hash[4], int8_t n_zeros) {
    if (n_zeros < 0 || n_zeros > 32) {
        fprintf(stderr, "n_zeros must be in [0,32]\n");
        exit(EXIT_FAILURE);
    }
    int8_t zero_bytes = n_zeros / 2;
    int8_t remaining_nibble = n_zeros % 2;

    uint8_t *bytes = (uint8_t *)hash;

    for (int i = 0; i < zero_bytes; i++) {
        if (bytes[i] != 0) return 0;
    }

    if (remaining_nibble && (bytes[zero_bytes] & 0b11110000) != 0) {
           return 0;
    }
    return 1;
}

static int64_t part1(FILE *input) {
    uint32_t hash[4];
    char chunk[CHUNK_SIZE] = { 0 };

    size_t n = fread(chunk, 1, CHUNK_SIZE, input);
    if (n == 64) {
        fprintf(stderr, "Input file can not be larger than 64 bytes");
        exit(EXIT_FAILURE);
    }

    int64_t i = 0;
    char passwd[8];
    char tmp[3];
    for (int passwd_idx = 0; passwd_idx < 8; passwd_idx++) {
        while (1) {
            int8_t should_break = 0;
            size_t n_digits = snprintf(chunk + n, 64 - n, "%llu", i);

            b_md5_init(hash);
            b_md5_finalise(hash, (uint8_t *)chunk, n + n_digits, (n + n_digits)*8);
            if (begins_n_zeros(hash, 5)) {
                md5_print(hash);
                printf("  %.*s\n", (int)(n+n_digits), chunk);
                should_break = 1;
            }

            chunk[n + n_digits] = 0;
            memset(chunk + CHUNK_SIZE - 8, 0, 8);
    
            i++;
            if (should_break) break;
        }
        sprintf(tmp, "%02x", ((uint8_t *)hash)[2]);
        passwd[passwd_idx] = tmp[1];
    }
    printf("\nPASSWD: %.*s\n\n", 8, passwd);

    return -1;
}

int8_t get_bit(uint8_t *bits, size_t i) {
    size_t d = i / 8;
    size_t r = i % 8;
    return (bits[d] & (1 << r)) ? 1 : 0;
}

void set_bit(uint8_t *bits, size_t i) {
    size_t d = i / 8;
    size_t r = i % 8;
    bits[d] |= (1 << r);
}

void print_bits(uint8_t ch) {
    for (int i = 7; i >= 0; --i) {
        putchar( (ch & (1 << i)) ? '1' : '0' );
    }
    putchar('\n');
}

static int64_t part2(FILE *input) {
    uint32_t hash[4];
    uint8_t *bytes = (uint8_t *)hash;
    uint8_t seen = 0;
    char chunk[CHUNK_SIZE] = { 0 };

    size_t n = fread(chunk, 1, CHUNK_SIZE, input);
    if (n == 64) {
        fprintf(stderr, "Input file can not be larger than 64 bytes");
        exit(EXIT_FAILURE);
    }

    int64_t i = 0;
    char passwd[9] = "--------";
    char tmp[3];
    while (seen != 255) {
        while (1) {
            int8_t should_break = 0;
            size_t n_digits = snprintf(chunk + n, 64 - n, "%llu", i);

            b_md5_init(hash);
            b_md5_finalise(hash, (uint8_t *)chunk, n + n_digits, (n + n_digits)*8);
            if (begins_n_zeros(hash, 5)) {
                md5_print(hash);
                printf("  %.*s\n", (int)(n+n_digits), chunk);
                int8_t idx = bytes[2] & 0b00001111;
                if ((idx < 8) && (get_bit(&seen, idx) == 0)) {
                    set_bit(&seen, idx);
                    sprintf(tmp, "%02x", bytes[3]);
                    passwd[idx] = tmp[0];
                    printf("PASSWD: %s (%c @ %d)\n\n", passwd, tmp[0], idx);
                    should_break = 1;
                }
            }

            chunk[n + n_digits] = 0;
            memset(chunk + CHUNK_SIZE - 8, 0, 8);

            i++;
            if (should_break) break;
        }
    }
    printf("\nPASSWD: %.*s\n\n", 8, passwd);

    return -1;
}

const aoc_day day05 = {
    .part1 = part1,
    .part2 = part2,
};
