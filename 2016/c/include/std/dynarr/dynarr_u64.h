#ifndef DYNARR_U64_H
#define DYNARR_U64_H


#include <stddef.h>
#include <stdint.h>


typedef struct {
    uint64_t *arr;
    size_t len;
    size_t cap;
} dynarr_u64_t;


void dynarr_u64__init(dynarr_u64_t *da);
void dynarr_u64__free(dynarr_u64_t *da);
void dynarr_u64__append(dynarr_u64_t *da, uint64_t val);
int8_t dynarr_u64__append_if_not_present(dynarr_u64_t *da, uint64_t val);
int8_t dynarr_u64__contains(dynarr_u64_t *da, uint64_t val);
int8_t dynarr_u64__remove_first_from_left(dynarr_u64_t *da, uint64_t val);
int8_t dynarr_u64__compress(dynarr_u64_t *da);
int8_t dynarr_u64__clear(dynarr_u64_t *da);
void dynarr_u64__print(dynarr_u64_t *da);
void dynarr_u64__print_stat(dynarr_u64_t *da);

#endif // DYNARR_U64_H
