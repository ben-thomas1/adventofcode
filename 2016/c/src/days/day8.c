#include "aoc.h"
#include "types.h"
#include "util/file.h"

#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define SCREEN_WIDTH    50
#define SCREEN_HEIGHT   6

typedef i8 screen_t[SCREEN_HEIGHT][SCREEN_WIDTH];

void screen__set_zero(screen_t screen) {
    memset(screen, 0, SCREEN_WIDTH * SCREEN_HEIGHT);
}

void screen__build_rect(screen_t screen, i32 w, i32 h) {
    assert((1 <= w) && (w <= SCREEN_WIDTH));
    assert((1 <= h) && (h <= SCREEN_HEIGHT));

    for (i32 i = 0; i < h; i++) {
        memset(&screen[i], 1, w);
    }
}

void screen__rot_row(screen_t screen, i32 rowid, i32 rotsteps) {
    rotsteps = ((rotsteps % SCREEN_WIDTH) + SCREEN_WIDTH) % SCREEN_WIDTH;

    i8 rembuf[SCREEN_WIDTH];
    i8 *row = screen[rowid];
    memcpy(rembuf, row + (SCREEN_WIDTH - rotsteps), rotsteps);
    memmove(row + rotsteps, row, SCREEN_WIDTH - rotsteps);
    memcpy(row, rembuf, rotsteps);
}

void screen__rot_col(screen_t screen, i32 colid, i32 rotsteps) {
    rotsteps = ((rotsteps % SCREEN_HEIGHT) + SCREEN_HEIGHT) % SCREEN_HEIGHT;
    i8 rembuf[SCREEN_HEIGHT];
    
    for (i32 i = 0; i < rotsteps; i++) {
        rembuf[i] = screen[SCREEN_HEIGHT - rotsteps + i][colid];
    }
    for (i32 i = 0; i < SCREEN_HEIGHT - rotsteps; i++) {
        screen[SCREEN_HEIGHT - i - 1][colid] = screen[SCREEN_HEIGHT - rotsteps - i - 1][colid];
    }
    for (i32 i = 0; i < rotsteps; i++) {
        screen[i][colid] = rembuf[i];
    }
}

void screen__print(screen_t screen) {
    for (i32 i = 0; i < SCREEN_HEIGHT; i++) {
        for (i32 j = 0; j < SCREEN_WIDTH; j++) {
            printf("%c", screen[i][j] ? '#' : '.');
        }
        printf("\n");
    }
}


typedef struct {
    char *data;
    i32 len;
} str_t;

typedef struct {
    char *data;
    i32 pos;
} lineiterator_t;

str_t li__next_line(lineiterator_t *li) {
    str_t rtn;
    rtn.data = li->data;
    rtn.len = 0;
    
    while ((li->data[li->pos] != '\n') && (li->data[li->pos] != '\0')) {
        rtn.len++;
        li->pos++;
    }
    return rtn;
}

typedef enum {
    SET_RECT,
    ROT_ROW,
    ROT_COL,
} move_e;

typedef struct {
    move_e type;
    i32 a; // x or y or w
    i32 b; // steps or h
} token_t;

token_t parse_line(str_t line) {
    token_t token;
    switch (line.data[1]) {
    case 'e': // rect
        token.type = SET_RECT;
        sscanf(line.data, "rect %dx%d", &token.a, &token.b);
        break;
    case 'o': // rot
        char *type;
        sscanf(line.data, "rotate %s y=%d by %d", type, &token.a, &token.b);
        token.type = SET_RECT;
        break;
    default:
        fprintf(stderr, "Unparsable line: %s\n", line.data);
        exit(EXIT_FAILURE);
    }
    return token;
}

/**
 *   str_t li__next_line(lineiterator_t *li) {
 *     str_t rtn = { li->data + li->pos, 0 };
 *     while (rtn.data[rtn.len] != '\n' && rtn.data[rtn.len] != '\0') {
 *      rtn.len++;
 *     }
 *     li->pos += rtn.len;
 *     if (rtn.data[rtn.len] == '\n') li->pos++;
 *     return rtn;
 * }
 *
 * token_t parse_line(str_t line) {
 *     token_t token;
 *     if (sscanf(line.data, "rect %dx%d", &token.a, &token.b) == 2) {
 *      token.type = SET_RECT;
 *     } else if (sscanf(line.data, "rotate row y=%d by %d", &token.a, &token.b) == 2) {
 *      token.type = ROT_ROW;
 *     } else if (sscanf(line.data, "rotate column x=%d by %d", &token.a, &token.b) == 2) {
 *      token.type = ROT_COL;
 *     } else {
 *      fprintf(stderr, "Unparsable line: %.*s\n", line.len, line.data);
 *      exit(EXIT_FAILURE);
 *     }
 *     return token;
 * }
 */

static i64 part1(FILE *input) {
    u8 *tofree;
    read_file(input, &tofree);
    char *data = (char *)tofree;

    lineiterator_t li;
    li.data = data;
    li.pos = 0;

    screen_t screen;
    screen__set_zero(screen);

    str_t line;
    token_t token;
    while ((line = li__next_line(&li)).len > 0) {
        token = parse_line(line)
        screen__update(screen, token);
    }

    screen__build_rect(screen, 3, 4);
    screen__print(screen);
    printf("\n\n");

    screen__rot_row(screen, 0, 2);
    screen__print(screen);
    printf("\n\n");

    screen__rot_col(screen, 1, 2);
    screen__print(screen);
    printf("\n\n");

    screen__rot_col(screen, 0, 0);
    screen__print(screen);
    printf("\n\n");

    screen__rot_col(screen, 0, 0);
    screen__print(screen);
    printf("\n\n");

    free(tofree);
    return -1;
}

static i64 part2(FILE *input) {
    return -1;
}

const aoc_day day08 = {
    .part1 = part1,
    .part2 = part2,
};
