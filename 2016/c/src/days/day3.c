#include "aoc.h"
#include "util/file.h"

#include <stdlib.h>


typedef struct triangle_t {
    int32_t a;
    int32_t b;
    int32_t c;
} triangle_t;


int32_t triangle__is_valid(triangle_t *t) {
    int32_t lo1, lo2, hi;
    if (t->a < t->b) {
        lo1 = t->a;
        hi = t->b;
    } else {
        lo1 = t->b;
        hi = t->a;
    }

    if (t->c < hi) {
        lo2 = t->c;
    } else {
        lo2 = hi;
        hi = t->c;
    }

    if (lo1 + lo2 <= hi) {
        return 0;
    }
    return 1;
}

static int64_t part1(FILE *input) {
    triangle_t tri;
    int32_t count = 0;

    while (fscanf(input, "%d %d %d", &tri.a, &tri.b, &tri.c) == 3) {
      count += triangle__is_valid(&tri);
    }

    return count;
}

static int64_t part2(FILE *input) {
    triangle_t t1, t2, t3;
    int32_t count = 0;

    while (fscanf(input, "%d %d %d", &t1.a, &t2.a, &t3.a) == 3) {
        fscanf(input, "%d %d %d", &t1.b, &t2.b, &t3.b);
        fscanf(input, "%d %d %d", &t1.c, &t2.c, &t3.c);
        count += triangle__is_valid(&t1);
        count += triangle__is_valid(&t2);
        count += triangle__is_valid(&t3);
    }
    return count;
}

const aoc_day day03 = {
    .part1 = part1,
    .part2 = part2,
};
