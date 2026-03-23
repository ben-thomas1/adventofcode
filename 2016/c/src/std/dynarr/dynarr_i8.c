#include "std/dynarr/dynarr_i8.h"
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


void dynarr_i8__init(dynarr_i8_t *da) {
    int8_t *ptr = malloc(DYNARR_INIT_SIZE * sizeof(int8_t));
    if (ptr == NULL) {
        fprintf(stderr, "Failed to allocate 16 bytes. Your computer sucks.");
        exit(EXIT_FAILURE);
    }
    da->arr = ptr;
    da->len = 0;
    da->cap = 16;
}

void dynarr_i8__free(dynarr_i8_t *da) {
    free(da->arr);
    da->cap = 0;
}

void dynarr_i8__append(dynarr_i8_t *da, int8_t val) {
    if (da->len >= da->cap) {
        size_t new_cap = calc_new_cap(da->len);
        int8_t *ptr = realloc(da->arr, new_cap * sizeof(int8_t));
        if (ptr == NULL) {
            fprintf(stderr, "Failed to realloc. Your computer sucks.");
            exit(EXIT_FAILURE);
        }
        da->arr = ptr;
        da->cap = new_cap;
    }
    da->arr[da->len++] = val;
}

void dynarr_i8__append_str(dynarr_i8_t *da, char *str) {
    while (*str != '\0') {
        dynarr_i8__append(da, *str++);
    }
}

// Appends val to end of dyn array if it is not already present
// Returns 0 if no append done, 1 if append done
int8_t dynarr_i8__append_if_not_present(dynarr_i8_t *da, int8_t val) {
    if (da->len >= da->cap) {
        size_t new_cap = calc_new_cap(da->len);
        int8_t *ptr = realloc(da->arr, new_cap * sizeof(int8_t));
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

int8_t dynarr_i8__contains(dynarr_i8_t *da, int8_t val) {
    for (size_t i = 0; i < da->len; i++) {
        if (da->arr[i] == val) return 1;
    }
    return 0;
}

int8_t dynarr_i8__remove_first_from_left(dynarr_i8_t *da, int8_t val) {
    for (size_t i = 0; i < da->len; i++) {
        if (da->arr[i] == val) {
            da->arr[i] = da->arr[--da->len];
            return 1;
        }
    }
    return 0;
}

int8_t dynarr_i8__compress(dynarr_i8_t *da) {
    if (da->len <= da->cap / 3) {
        size_t new_cap = da->cap / 2;
        int8_t *ptr = realloc(da->arr, new_cap * sizeof(int8_t));
        da->arr = ptr;
        da->cap = new_cap;
        return 1;
    }
    return 0;
}

void dynarr_i8__print(dynarr_i8_t *da) {
    printf("[ ");
    for (size_t i = 0; i < da->len; i++) {
        printf("%d ", da->arr[i]);
    }
    printf("]\n");
}

void dynarr_i8__print_stat(dynarr_i8_t *da) {
    printf("<DA<i8>, len: %ld, cap: %ld>\n", da->len, da->cap);
}
