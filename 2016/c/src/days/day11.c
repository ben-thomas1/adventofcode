#include "aoc.h"
#include "types.h"
#include "util/file.h"
#include "std/dynarr/dynarr_u64.h"
#include "std/hset/hset_u64.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_PAIRS   8
#define N_FLOORS    4


typedef struct {
    i8 elevator;
    i8 n_pairs;
    i8 gen[MAX_PAIRS];
    i8 chip[MAX_PAIRS];
} state_t;

static void init_state(state_t *state, i8 part) {
    state->elevator = 0;
    state->n_pairs = part == 1 ? 5 : 7;
    // prometheum
    state->gen[0] = 0;
    state->chip[0] = 0;
    // cobalt
    state->gen[1] = 1;
    state->chip[1] = 2;
    // curium
    state->gen[2] = 1;
    state->chip[2] = 2;
    // ruthenium
    state->gen[3] = 1;
    state->chip[3] = 2;
    // plutonium
    state->gen[4] = 1;
    state->chip[4] = 2;
    
    if (part == 1) return;
    
    // elerium
    state->gen[5] = 0;
    state->chip[5] = 0;
    // dilithium
    state->gen[6] = 0;
    state->chip[6] = 0;
}

static void print_state(state_t *state) {
    printf("Elevator: %d\n", state->elevator);
    printf("Pairs: %d\n", state->n_pairs);
    for (i32 i = 0; i < state->n_pairs; i++) {
        printf("  %d: g:%d, c:%d\n", i, state->gen[i], state->chip[i]);
    }
    printf("\n");
}

static i32 cmp_u8(const void *a, const void *b) {
    u8 x = *(u8 *)a;
    u8 y = *(u8 *)b;
    return x - y;
}

static void canonicalise_state(state_t *state) {
    u8 arr[MAX_PAIRS] = { 0 };

    for (i32 i = 0; i < state->n_pairs; i++) {
        arr[i] |= state->gen[i];
        arr[i] |= state->chip[i] << 4;
    }

    qsort(arr, state->n_pairs, sizeof(u8), cmp_u8);

    for (i32 i = 0; i < state->n_pairs; i++) {
        state->gen[i] = arr[i] & 0b00001111;
        state->chip[i] = arr[i] >> 4;
    }
}

static i8 is_valid_state(state_t *state) {
    i8 gen_on_floor[N_FLOORS] = { 0 };
    for (i32 i = 0; i < state->n_pairs; i++) {
        gen_on_floor[state->gen[i]] = 1;
    }
    for (i32 i = 0; i < state->n_pairs; i++) {
        if (state->gen[i] != state->chip[i] && gen_on_floor[state->chip[i]]) {
            return 0;
        }
    }
    return 1;
}

static u64 encode(state_t *state) {
    assert(state->n_pairs < (1 << 6));
    u64 encoding = state->n_pairs;

    assert(state->elevator < 4);
    encoding |= state->elevator << 6;

    i32 shift = 8;
    for (i32 i = 0; i < state->n_pairs; i++) {
        assert(state->gen[i] < 4);
        assert(state->chip[i] < 4);
        encoding |= (u64)state->gen[i] << shift;
        shift += 2;
        encoding |= (u64)state->chip[i] << shift;
        shift += 2;
    }
    return encoding;
}

static state_t decode(u64 encoding) {
    state_t state = { 0 };
    state.n_pairs  = encoding & 0b00111111;
    state.elevator = (encoding & 0b11000000) >> 6;
    encoding >>= 8;
    for (i32 i = 0; i < state.n_pairs; i++) {
        state.gen[i] = encoding & 0b11;
        encoding >>= 2;
        state.chip[i] = encoding & 0b11;
        encoding >>= 2;
    }
    return state;
}

static u64 goal_encoding(i8 n_pairs) {
    state_t g = { .elevator = 3, .n_pairs = n_pairs };
    for (i8 i = 0; i < n_pairs; i++) { g.gen[i] = 3; g.chip[i] = 3; }
    canonicalise_state(&g);
    return encode(&g);
}

// Validate, canonicalise, dedup via `visited`, and queue the encoding in
// `states`. Returns 1 if a new (previously unseen) state was added.
static i64 try_add_state(state_t *ns, hset_u64_t *visited, dynarr_u64_t *states) {
    if (!is_valid_state(ns)) return 0;
    canonicalise_state(ns);
    u64 enc = encode(ns);
    if (!hset_u64__insert(visited, enc)) return 0;  // already seen
    dynarr_u64__append(states, enc);
    return 1;
}

// Generate every valid, unseen state reachable from `state` in one elevator
// move (1 or 2 items, exactly one floor up or down). Appends their encodings to
// `states` and marks them in `visited`. Returns the number of states added.
static i64 enumerate_moves(state_t *state, hset_u64_t *visited, dynarr_u64_t *states) {
    i8 e = state->elevator;

    // Movable items on the elevator's floor: kind 0 = generator, 1 = chip;
    // idx = which pair the item belongs to.
    i8 item_kind[2 * MAX_PAIRS];
    i8 item_idx[2 * MAX_PAIRS];
    i32 n_items = 0;
    for (i32 i = 0; i < state->n_pairs; i++) {
        if (state->gen[i] == e)  { item_kind[n_items] = 0; item_idx[n_items] = (i8)i; n_items++; }
        if (state->chip[i] == e) { item_kind[n_items] = 1; item_idx[n_items] = (i8)i; n_items++; }
    }

    // Reachable floors: one up and/or one down.
    i8 dests[2];
    i32 n_dests = 0;
    if (e + 1 < N_FLOORS) dests[n_dests++] = (i8)(e + 1);
    if (e - 1 >= 0)       dests[n_dests++] = (i8)(e - 1);

    i64 added = 0;
    for (i32 d = 0; d < n_dests; d++) {
        i8 dest = dests[d];
        for (i32 a = 0; a < n_items; a++) {
            // Move a single item.
            state_t one = *state;
            one.elevator = dest;
            if (item_kind[a] == 0) one.gen[item_idx[a]] = dest;
            else                   one.chip[item_idx[a]] = dest;
            added += try_add_state(&one, visited, states);

            // Move a pair of items.
            for (i32 b = a + 1; b < n_items; b++) {
                state_t two = *state;
                two.elevator = dest;
                if (item_kind[a] == 0) two.gen[item_idx[a]] = dest;
                else                   two.chip[item_idx[a]] = dest;
                if (item_kind[b] == 0) two.gen[item_idx[b]] = dest;
                else                   two.chip[item_idx[b]] = dest;
                added += try_add_state(&two, visited, states);
            }
        }
    }
    return added;
}

static i64 min_path(state_t *initial_state) {
    dynarr_u64_t queue, next, tmp;
    dynarr_u64__init(&queue);
    dynarr_u64__init(&next);
    
    dynarr_u64__append(&queue, encode(initial_state));

    u64 target = goal_encoding(initial_state->n_pairs);

    hset_u64_t visited;
    hset_u64__init(&visited, 1 << 16);
    hset_u64__insert(&visited, encode(initial_state));

    state_t state;
    i32 count = 0;
    while (queue.len > 0) {
        for (size_t i = 0; i < queue.len; i++) {
            if (queue.arr[i] == target) {
                dynarr_u64__free(&queue);
                dynarr_u64__free(&next);
                hset_u64__free(&visited);
                return count;
            }
            state = decode(queue.arr[i]);
            enumerate_moves(&state, &visited, &next);
        }
        dynarr_u64__clear(&queue);
        tmp = queue;
        queue = next;
        next = tmp;
        count++;
    }
    dynarr_u64__free(&queue);
    dynarr_u64__free(&next);
    hset_u64__free(&visited);
    return -1;
}

static i64 part1(FILE *input) {
    (void)input;
    state_t state;
    init_state(&state, 1);
    canonicalise_state(&state);
    print_state(&state);
    return min_path(&state);
}

static i64 part2(FILE *input) {
    (void)input;
    (void)input;
    state_t state;
    init_state(&state, 2);
    canonicalise_state(&state);
    // print_state(&state);
    return min_path(&state);
}

const aoc_day day11 = {
    .part1 = part1,
    .part2 = part2,
};
