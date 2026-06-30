#include "std/dynarr/dynarr_u64.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define DYNARR_INIT_SIZE 16
#define MAX_LEN_FOR_CAP_DOUBLE 1 << 30 // 1 GiB


static size_t calc_new_cap(size_t len) {
    if (len == 0) return DYNARR_INIT_SIZE;
    if (len >= MAX_LEN_FOR_CAP_DOUBLE) return len + (MAX_LEN_FOR_CAP_DOUBLE);
    return len * 2;
}


void dynarr_u64__init(dynarr_u64_t *da) {
    uint64_t *ptr = malloc(DYNARR_INIT_SIZE * sizeof(uint64_t));
    if (ptr == NULL) {
        fprintf(stderr, "Failed to allocate 16 bytes. Your computer sucks.");
        exit(EXIT_FAILURE);
    }
    da->arr = ptr;
    da->len = 0;
    da->cap = 16;
}

void dynarr_u64__free(dynarr_u64_t *da) {
    free(da->arr);
    da->cap = 0;
}

void dynarr_u64__append(dynarr_u64_t *da, uint64_t val) {
    if (da->len >= da->cap) {
        size_t new_cap = calc_new_cap(da->len);
        uint64_t *ptr = realloc(da->arr, new_cap * sizeof(uint64_t));
        if (ptr == NULL) {
            fprintf(stderr, "Failed to realloc. Your computer sucks.");
            exit(EXIT_FAILURE);
        }
        da->arr = ptr;
        da->cap = new_cap;
    }
    da->arr[da->len++] = val;
}

// Appends val to end of dyn array if it is not already present
// Returns 0 if no append done, 1 if append done
int8_t dynarr_u64__append_if_not_present(dynarr_u64_t *da, uint64_t val) {
    if (da->len >= da->cap) {
        size_t new_cap = calc_new_cap(da->len);
        uint64_t *ptr = realloc(da->arr, new_cap * sizeof(uint64_t));
        if (ptr == NULL) {
            fprintf(stderr, "Failed to realloc. Your computer sucks.");
            exit(EXIT_FAILURE);
        }
        da->arr = ptr;
        da->cap = new_cap;
    }
    for (size_t i = 0; i < da->len; i++) {
        if (da->arr[i] == val) return 0;
    }
    da->arr[da->len++] = val;
    return 1;
}

int8_t dynarr_u64__contains(dynarr_u64_t *da, uint64_t val) {
    for (size_t i = 0; i < da->len; i++) {
        if (da->arr[i] == val) return 1;
    }
    return 0;
}

int8_t dynarr_u64__remove_first_from_left(dynarr_u64_t *da, uint64_t val) {
    for (size_t i = 0; i < da->len; i++) {
        if (da->arr[i] == val) {
            da->arr[i] = da->arr[--da->len];
            return 1;
        }
    }
    return 0;
}

int8_t dynarr_u64__compress(dynarr_u64_t *da) {
    if (da->len <= da->cap / 3) {
        size_t new_cap = da->cap / 2;
        uint64_t *ptr = realloc(da->arr, new_cap * sizeof(uint64_t));
        da->arr = ptr;
        da->cap = new_cap;
        return 1;
    }
    return 0;
}

int8_t dynarr_u64__clear(dynarr_u64_t *da) {
    da->len = 0;
}


void dynarr_u64__print(dynarr_u64_t *da) {
    printf("[ ");
    for (size_t i = 0; i < da->len; i++) {
        printf("%lld ", da->arr[i]);
    }
    printf("]\n");
}

void dynarr_u64__print_stat(dynarr_u64_t *da) {
    printf("<DA<u64>, len: %ld, cap: %ld>\n", da->len, da->cap);
}
