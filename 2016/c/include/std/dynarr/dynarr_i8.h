#ifndef DYNARR_I8_H
#define DYNARR_I8_H


#include <stddef.h>
#include <stdint.h>


typedef struct dynarr_i8 {
    int8_t *arr;
    size_t len;
    size_t cap;
} dynarr_i8_t;


void dynarr_i8__init(dynarr_i8_t *da);
void dynarr_i8__free(dynarr_i8_t *da);
void dynarr_i8__append(dynarr_i8_t *da, int8_t val);
void dynarr_i8__append_str(dynarr_i8_t *da, char *str);
int8_t dynarr_i8__append_if_not_present(dynarr_i8_t *da, int8_t val);
int8_t dynarr_i8__contains(dynarr_i8_t *da, int8_t val);
int8_t dynarr_i8__remove_first_from_left(dynarr_i8_t *da, int8_t val);
int8_t dynarr_i8__compress(dynarr_i8_t *da);
void dynarr_i8__print(dynarr_i8_t *da);
void dynarr_i8__print_stat(dynarr_i8_t *da);

#endif // DYNARR_I8_H
