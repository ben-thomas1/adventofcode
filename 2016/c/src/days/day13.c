#include "aoc.h"
#include <bstd/types.h>

#include <bstd/hset/hset_std.h>
#include <stdint.h>

typedef struct {
    u64 x, y;
} point_t;

#define B_T point_t
#define B_HSET_NAME b_hset_point
#define B_HSET_HASH(p) b_hset_mix64((p).x * 73856093u ^ (p).y * 19349663u)
#define B_HSET_EQ(a, b) ((a).x == (b).x && (a).y == (b).y)
#define B_HSET_PRINT_ELEM(p) printf("(%llu,%llu) ", (p).x, (p).y)
#include <bstd/hset/hset_tmpl.h>

#define B_T point_t
#define B_DA_NAME b_da_point
#define B_DA_PRINT_ELEM(p) printf("(%llu,%llu) ", (p).x, (p).y)
#define B_DA_EQ(a, b) ((a).x == (b).x && (a).y == (b).y)
#include <bstd/da/da_tmpl.h>

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

#define HSET_N_BUCKETS 64
#define QUEUE_INIT_SIZE 64

#define TARGET_X 31
#define TARGET_Y 39


static u64 read_input(FILE *f) {
    u64 seed;
    fscanf(f, "%llu", &seed);
    return seed;
}

static i8 is_wall(u64 x, u64 y, u64 seed) {
    u64 z = x*x + 3*x + 2*x*y + y + y*y + seed;
    i32 count = 0;
    while (z) {
        count += z & 1;
        z >>= 1;
    }
    return count % 2;
}

 
static i64 part1(FILE *input) {
    u64 seed = read_input(input);
    assert(!is_wall(TARGET_X, TARGET_Y, seed));

    b_hset_point_t seen;
    b_hset_point_init(&seen, HSET_N_BUCKETS); // TODO: Why generics not working?

    b_da_point_t curr, next, tmp;
    b_da_point_init(&curr, QUEUE_INIT_SIZE);
    b_da_point_init(&next, QUEUE_INIT_SIZE);

    point_t point = { 1, 1 };
    point_t test;
    b_hset_point_insert(&seen, point);
    b_da_point_append(&curr, point);

    i32 count = 0;
    while (curr.len > 0) {
        for (size_t i = 0; i < curr.len; i++) {
            point = curr.base[i];
            if (point.x > 0) {
                test = (point_t){ point.x - 1, point.y };
                if (test.x == TARGET_X && test.y == TARGET_Y) {
                    goto cleanup;
                }
                if (!is_wall(test.x, test.y, seed) &&
                    !b_hset_point_contains(&seen, test)) {
                        b_hset_point_insert(&seen, test);
                        b_da_point_append(&next, test);
                }
            }
            if (point.x < UINT64_MAX) {
                test = (point_t){ point.x + 1, point.y };
                if (test.x == TARGET_X && test.y == TARGET_Y) {
                    goto cleanup;
                }
                if (!is_wall(test.x, test.y, seed) &&
                    !b_hset_point_contains(&seen, test)) {
                        b_hset_point_insert(&seen, test);
                        b_da_point_append(&next, test);
                }
            }
            if (point.y > 0) {
                test = (point_t){ point.x, point.y - 1 };
                if (test.x == TARGET_X && test.y == TARGET_Y) {
                    goto cleanup;
                }
                if (!is_wall(test.x, test.y, seed) &&
                    !b_hset_point_contains(&seen, test)) {
                        b_hset_point_insert(&seen, test);
                        b_da_point_append(&next, test);
                }
            }
            if (point.y < UINT64_MAX) {
                test = (point_t){ point.x, point.y + 1 };
                if (test.x == TARGET_X && test.y == TARGET_Y) {
                    goto cleanup;
                }
                if (!is_wall(test.x, test.y, seed) &&
                    !b_hset_point_contains(&seen, test)) {
                        b_hset_point_insert(&seen, test);
                        b_da_point_append(&next, test);
                }
            }
        }
        b_da_point_clear(&curr);
        tmp = next;
        next = curr;
        curr = tmp;
        count++;
    }
    return -1;

cleanup:
    b_da_point_free(&curr);
    b_da_point_free(&next);
    b_hset_point_free(&seen);
    return count + 1;
}

static i64 part2(FILE *input) {
    u64 seed = read_input(input);
    assert(!is_wall(TARGET_X, TARGET_Y, seed));

    b_hset_point_t seen;
    b_hset_point_init(&seen, HSET_N_BUCKETS); // TODO: Why generics not working?

    b_da_point_t curr, next, tmp;
    b_da_point_init(&curr, QUEUE_INIT_SIZE);
    b_da_point_init(&next, QUEUE_INIT_SIZE);

    point_t point = { 1, 1 };
    point_t test;
    b_hset_point_insert(&seen, point);
    b_da_point_append(&curr, point);

    i32 count = 0;
    while (curr.len > 0) {
        for (size_t i = 0; i < curr.len; i++) {
            point = curr.base[i];
            if (point.x > 0) {
                test = (point_t){ point.x - 1, point.y };
                if (!is_wall(test.x, test.y, seed) &&
                    !b_hset_point_contains(&seen, test)) {
                        b_hset_point_insert(&seen, test);
                        b_da_point_append(&next, test);
                }
            }
            if (point.x < UINT64_MAX) {
                test = (point_t){ point.x + 1, point.y };
                if (!is_wall(test.x, test.y, seed) &&
                    !b_hset_point_contains(&seen, test)) {
                        b_hset_point_insert(&seen, test);
                        b_da_point_append(&next, test);
                }
            }
            if (point.y > 0) {
                test = (point_t){ point.x, point.y - 1 };
                if (!is_wall(test.x, test.y, seed) &&
                    !b_hset_point_contains(&seen, test)) {
                        b_hset_point_insert(&seen, test);
                        b_da_point_append(&next, test);
                }
            }
            if (point.y < UINT64_MAX) {
                test = (point_t){ point.x, point.y + 1 };
                if (!is_wall(test.x, test.y, seed) &&
                    !b_hset_point_contains(&seen, test)) {
                        b_hset_point_insert(&seen, test);
                        b_da_point_append(&next, test);
                }
            }
        }
        b_da_point_clear(&curr);
        tmp = next;
        next = curr;
        curr = tmp;
        count++;
        if (count >= 50) break;
    }
    size_t n_points = seen.len;

    b_da_point_free(&curr);
    b_da_point_free(&next);
    b_hset_point_free(&seen);
    return n_points;
}


const aoc_day day13 = {
    .part1 = part1,
    .part2 = part2,
};
