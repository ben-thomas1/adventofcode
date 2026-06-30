/*
 * cbuff_tmpl.h - generic circular buffer template.
 *
 * Instantiate by defining T (the element type) then including this file:
 *
 *     #define T i32
 *     #define CBUFF_FMT "%d"
 *     #include "std/cbuff/cbuff_tmpl.h"
 *
 * Inputs:
 *   T                  (required) element type, e.g. i32 or some struct typedef
 *   CBUFF_NAME         (optional) buffer name override; defaults to cbuff_<T>.
 *                      Use it when T's spelling is unwanted in identifiers
 *                      (e.g. a typedef ending in _t -> name would double up).
 *   CBUFF_FMT          (optional) printf format for one scalar element, e.g.
 *                      "%d". Used to derive CBUFF_PRINT_ELEM for scalars.
 *   CBUFF_PRINT_ELEM(x)(optional) expression printing one element including its
 *                      trailing separator, e.g. printf("(%d,%d) ", x.r, x.c).
 *
 * If neither CBUFF_FMT nor CBUFF_PRINT_ELEM is defined, no print() is emitted.
 *
 * This header intentionally has NO include guard: it is included once per type.
 * All input and helper macros are #undef'd at the end so the next instantiation
 * starts clean.
 */

#include "types.h"

#include <stdio.h>
#include <stdlib.h>

#ifndef T
#error "cbuff_tmpl.h requires T to be defined"
#endif

#define CB_CAT_(a, b) a##b
#define CB_CAT(a, b)  CB_CAT_(a, b)

#ifndef CBUFF_NAME
#define CBUFF_NAME CB_CAT(cbuff_, T)
#endif

#define CB_T     CB_CAT(CBUFF_NAME, _t)
#define CB_FN(m) CB_CAT(CB_CAT(CBUFF_NAME, __), m)

typedef struct {
    T  *base;
    i32 head;
    i32 tail;
    i32 cap;
    i32 size;
} CB_T;

static inline i8 CB_FN(init)(CB_T *cb, size_t cap) {
    T *base = malloc(cap * sizeof(T));
    if (base == NULL) {
        fprintf(stderr, "Could not malloc %zu items of size %zu bytes\n", cap, sizeof(T));
        return 1;
    }
    cb->base = base;
    cb->head = 0;
    cb->tail = 0;
    cb->cap  = (i32)cap;
    cb->size = 0;
    return 0;
}

static inline void CB_FN(free)(CB_T *cb) {
    free(cb->base);
}

static inline i8 CB_FN(enqueue)(CB_T *cb, T val) {
    if (cb->size >= cb->cap) {
        fprintf(stderr, "Could not enqueue val. Queue full!\n");
        return 1;
    }
    cb->base[cb->tail] = val;
    cb->tail = (cb->tail + 1) % cb->cap;
    cb->size++;
    return 0;
}

static inline i8 CB_FN(dequeue)(CB_T *cb, T *val) {
    if (cb->size <= 0) {
        fprintf(stderr, "Could not dequeue val. Queue empty!\n");
        return 1;
    }
    *val = cb->base[cb->head];
    cb->head = (cb->head + 1) % cb->cap;
    cb->size--;
    return 0;
}

static inline void CB_FN(print_stat)(CB_T *cb) {
    printf("cbuff: head: %d, tail: %d, size: %d, cap: %d\n",
           cb->head, cb->tail, cb->size, cb->cap);
}

#if !defined(CBUFF_PRINT_ELEM) && defined(CBUFF_FMT)
#define CBUFF_PRINT_ELEM(x) printf(CBUFF_FMT " ", (x))
#endif

#ifdef CBUFF_PRINT_ELEM
static inline void CB_FN(print)(CB_T *cb) {
    CB_FN(print_stat)(cb);
    for (i32 i = cb->head; i < cb->head + cb->size; i++) {
        CBUFF_PRINT_ELEM(cb->base[i % cb->cap]);
    }
    printf("\n");
}
#endif

#undef CB_CAT_
#undef CB_CAT
#undef CB_T
#undef CB_FN
#undef CBUFF_NAME
#undef T
#ifdef CBUFF_FMT
#undef CBUFF_FMT
#endif
#ifdef CBUFF_PRINT_ELEM
#undef CBUFF_PRINT_ELEM
#endif
