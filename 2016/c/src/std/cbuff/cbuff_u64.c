#include "std/cbuff/cbuff_u64.h"

#include <stdio.h>


i8 cbuff_u64__init(cbuff_u64_t *cbuff, size_t cap) {
    u64 *base = malloc(cap * sizeof(u64));
    if (base == NULL) {
        fprintf(stderr, "Could not malloc %zu items of size %zu bytes\n", cap, sizeof(u64));
        return 1;
    }
    cbuff->base = base;
    cbuff->head = 0;
    cbuff->tail = 0;
    cbuff->cap  = (i32)cap;
    cbuff->size = 0;
    return 0;
}

void cbuff_u64__free(cbuff_u64_t *cbuff) {
    free(cbuff->base);
}

i8 cbuff_u64__enqueue(cbuff_u64_t *cbuff, u64 val) {
    if (cbuff->size >= cbuff->cap) {
        fprintf(stderr, "Could not enqueue val. Queue full!\n");
        return 1;
    }
    cbuff->base[cbuff->tail] = val;
    cbuff->tail = (cbuff->tail + 1) % cbuff->cap;
    cbuff->size++;
    return 0;
}

i8 cbuff_u64__dequeue(cbuff_u64_t *cbuff, u64 *val) {
    if (cbuff->size <= 0) {
        fprintf(stderr, "Could not dequeue val. Queue empty!\n");
        return 1;
    }
    *val = cbuff->base[cbuff->head];
    cbuff->head = (cbuff->head + 1) % cbuff->cap;
    cbuff->size--;
    return 0;
}


void cbuff_u64__print(cbuff_u64_t *cbuff) {
    cbuff_u64__print_stat(cbuff);
    for (i32 i = cbuff->head; i < cbuff->head + cbuff->size; i++) {
        printf("%llu ", cbuff->base[i % cbuff->cap]);
    }
    printf("\n");
}

void cbuff_u64__print_stat(cbuff_u64_t *cbuff) {
    printf("cbuff: head: %d, tail: %d, size: %d, cap: %d\n", cbuff->head, cbuff->tail, cbuff->size, cbuff->cap);
}

