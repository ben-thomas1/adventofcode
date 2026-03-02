#ifndef HSET_U64_H
#define HSET_U64_H


#include "std/dynarr/dynarr_u64.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>


typedef struct hset_u64_t {
    dynarr_u64_t *arr;
    size_t len;
    size_t n_buckets;
} hset_u64_t;


int64_t hash(int64_t val);
void hset_u64__init(hset_u64_t *hs, size_t n_buckets);
void hset_u64__free(hset_u64_t *hs);

uint8_t hset_u64__insert(hset_u64_t *hs, uint64_t val);
uint8_t hset_u64__contains(hset_u64_t *hs, uint64_t val);
uint8_t hset_u64__remove(hset_u64_t *hs, uint64_t val);

void hset_u64__print(hset_u64_t *hs);
void hset_u64__print_extended(hset_u64_t *hs);
void hset_u64__print_stat(hset_u64_t *hs);

#endif // HSET_U64_H
