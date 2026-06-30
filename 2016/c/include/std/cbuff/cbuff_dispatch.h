/*
 * cbuff_dispatch.h - generate type-generic cbuff__* entry points (C11 _Generic).
 *
 * The registry is owned by the *consuming project*, not the std lib, so a repo
 * can freely mix std scalar buffers with its own struct buffers. Usage:
 *
 *     #include "std/cbuff/cbuff_i32.h"   // std scalar instantiation(s)
 *     #include "cbuff_widget.h"          // your own instantiation
 *
 *     #define CBUFF_TYPES(X)  X(i32) X(widget)
 *     #include "std/cbuff/cbuff_dispatch.h"
 *
 * Each X(N) names a buffer (matches cbuff_<N>_t and cbuff_<N>__*). CBUFF_TYPES
 * must stay defined wherever cbuff__* is used (it is re-expanded at each call
 * site), so define it in a project header that all users include.
 *
 * Every registered type MUST provide a print() (define CBUFF_FMT or
 * CBUFF_PRINT_ELEM in its instantiation). A storage-only type should be left
 * out of the registry and used through its typed functions directly.
 *
 * Passing an unregistered type to any cbuff__* macro is a hard compile error
 * (there is no default association).
 */

#ifndef CBUFF_TYPES
#error "define CBUFF_TYPES(X) before including std/cbuff/cbuff_dispatch.h"
#endif

#ifndef CBUFF_DISPATCH_H
#define CBUFF_DISPATCH_H

/* Each association carries a LEADING comma so the generated _Generic list never
 * has a trailing comma (which the grammar forbids), for any number of types. */
#define CBUFF_A_init(N)       , cbuff_##N##_t *: cbuff_##N##__init
#define CBUFF_A_free(N)       , cbuff_##N##_t *: cbuff_##N##__free
#define CBUFF_A_enqueue(N)    , cbuff_##N##_t *: cbuff_##N##__enqueue
#define CBUFF_A_dequeue(N)    , cbuff_##N##_t *: cbuff_##N##__dequeue
#define CBUFF_A_print(N)      , cbuff_##N##_t *: cbuff_##N##__print
#define CBUFF_A_print_stat(N) , cbuff_##N##_t *: cbuff_##N##__print_stat

#define cbuff__init(cb, cap)  _Generic((cb) CBUFF_TYPES(CBUFF_A_init))((cb), (cap))
#define cbuff__free(cb)       _Generic((cb) CBUFF_TYPES(CBUFF_A_free))((cb))
#define cbuff__enqueue(cb, v) _Generic((cb) CBUFF_TYPES(CBUFF_A_enqueue))((cb), (v))
#define cbuff__dequeue(cb, p) _Generic((cb) CBUFF_TYPES(CBUFF_A_dequeue))((cb), (p))
#define cbuff__print(cb)      _Generic((cb) CBUFF_TYPES(CBUFF_A_print))((cb))
#define cbuff__print_stat(cb) _Generic((cb) CBUFF_TYPES(CBUFF_A_print_stat))((cb))

#endif // CBUFF_DISPATCH_H
