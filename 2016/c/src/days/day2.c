#include "aoc.h"
#include "std/dynarr/dynarr_i8.h"
#include "util/file.h"

#include <stdio.h>
#include <stdlib.h>


int32_t keypad[3][3] = {{ 1, 2, 3 },
                        { 4, 5, 6 },
                        { 7, 8, 9 }};

uint8_t keypad2[5][5] = {{  0,   0,  '1',  0,   0  },
                         {  0,  '2', '3', '4',  0  },
                         { '5', '6', '7', '8', '9' },
                         {  0,  'A', 'B', 'C',  0  },
                         {  0,   0,  'D',  0,   0  }};

static u8 *parse_line(u8 *s, int8_t *val) {
    int8_t x, y;
    char c;

    x = y = 1;
    while ((c = *(s++)) != '\n' && c != '\0') {
        switch (c) {
        case 'U':
            if (y > 0) y--;
            break;
        case 'D':
            if (y < 2) y++;
            break;
        case 'R':
            if (x < 2) x++;
            break;
        case 'L':
            if (x > 0) x--;
            break;
        default:
            fprintf(stderr, "UNRECOGNISED CHARACTER IN FILE. EXITING");
            exit(EXIT_FAILURE);
        }
    }
    *val = keypad[y][x];
    return ++s;
}

static int64_t part1(FILE *input) {
    dynarr_i8_t digits;
    dynarr_i8__init(&digits);
    u8 *data;
    read_file(input, &data);
    u8 *tofree = data;
    int8_t d;

    while (*data != '\0') {
        data = parse_line(data, &d);
        dynarr_i8__append(&digits, d);
    }

    int out = 0;
    for (size_t i = 0; i < digits.len; i++) {
        out = out * 10 + digits.arr[i];
    }
    dynarr_i8__free(&digits);
    free(tofree);
    return out;
}

/**
 * TL: y = -x + 2
 * TR: y =  x - 2
 * BL: y =  x + 2
 * BR: y = -x + 6
**/
u8 *parse_line2(u8 *s, int8_t *val) {
    int8_t x = 0;
    int8_t y = 2;
    char c;

    while ((c = *(s++)) != '\n' && c != '\0') {
    // printf("%c %c -> ", keypad2[y][x], c);
        switch (c) {
        case 'U':
            if ((x + y > 2) && (x - y < 2)) y--; // TL && TR
            break;
        case 'D':
            if ((y - x < 2) && (y + x < 6)) y++; // BL && BR
            break;
        case 'R':
            if ((x - y < 2) && (y + x < 6)) x++; // TR && BR
            break;
        case 'L':
            if ((x + y > 2) && (y - x < 2)) x--; // TL && BL
            break;
        default:
            fprintf(stderr, "UNRECOGNISED CHARACTER IN FILE. EXITING");
            exit(EXIT_FAILURE);
        }
        // printf("%c\n", keypad2[y][x]);
    }
    *val = keypad2[y][x];
    return ++s;
}

static int64_t part2(FILE *input) {
    dynarr_i8_t digits;
    dynarr_i8__init(&digits);
    u8 *data;
    read_file(input, &data);
    u8 *tofree = data;
    int8_t d;

    // int i = 0;
    while (*data != '\0') {
        // printf("\n\nLine: %d\n\n", i++);
        data = parse_line2(data, &d);
        dynarr_i8__append(&digits, d);
    }
    for (size_t i = 0; i < digits.len; i++) {
        printf("%c", digits.arr[i]);
    }
    printf("\n");
    dynarr_i8__free(&digits);
    free(tofree);
    return -1;
}

const aoc_day day02 = {
    .part1 = part1,
    .part2 = part2,
};
