#include "std/hset/hset_u64.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>


int64_t hash(int64_t val) {
    return val;
}


void hset_u64__init(hset_u64_t *hs, size_t n_buckets) {
    dynarr_u64_t *ptr = malloc(n_buckets * sizeof(dynarr_u64_t));
    hs->arr = ptr;
    hs->len = 0;
    hs->n_buckets = n_buckets;

    for (size_t i = 0; i < n_buckets; i++) {
        dynarr_u64__init(&hs->arr[i]); // Is this precedence correct?
    }
}

void hset_u64__free(hset_u64_t *hs) {
    for (size_t i = 0; i < hs->n_buckets; i++) {
        dynarr_u64__free(&hs->arr[i]);
    }
    free(hs->arr);
}

uint8_t hset_u64__insert(hset_u64_t *hs, uint64_t val) {
    size_t bucket = hash(val) % hs->n_buckets;
    uint8_t inserted = dynarr_u64__append_if_not_present(&hs->arr[bucket], val);
    if (inserted) {
        hs->len++;
        return 1;
    }
    return 0;
}

uint8_t hset_u64__contains(hset_u64_t *hs, uint64_t val) {
    size_t bucket = hash(val) % hs->n_buckets;
    return dynarr_u64__contains(&hs->arr[bucket], val);
}

uint8_t hset_u64__remove(hset_u64_t *hs, uint64_t val) {
    size_t bucket = hash(val) % hs->n_buckets;
    int removed = dynarr_u64__remove_first_from_left(&hs->arr[bucket], val);
    if (removed) hs->len--;
    return removed;
}

void hset_u64__print(hset_u64_t *hs) {
    printf("{ ");
    for (size_t i = 0; i < hs->n_buckets; i++) {
        dynarr_u64_t *da = &hs->arr[i];
        for (size_t j = 0; j < da->len; j++) {
            printf("%lld ", da->arr[j]);
        }
    }
    printf("}\n");
}

void hset_u64__print_extended(hset_u64_t *hs) {
    for (size_t i = 0; i < hs->n_buckets; i++) {
        printf("bucket %03ld: ", i);
        dynarr_u64__print(&hs->arr[i]);
    }
}

void hset_u64__print_stat(hset_u64_t *hs) {
    printf("HashSet\n");
    for (size_t i = 0; i < hs->n_buckets; i++) {
        printf("bucket %03ld: ", i);
        dynarr_u64__print_stat(&hs->arr[i]);
    }
}
