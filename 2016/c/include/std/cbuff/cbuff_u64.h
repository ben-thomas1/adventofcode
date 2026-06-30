#include "types.h"

#include <stdlib.h>

typedef struct {
    u64 *base;
    i32 head;
    i32 tail;
    i32 cap;
    i32 size;
} cbuff_u64_t;

i8 cbuff_u64__init(cbuff_u64_t *cbuff, size_t cap);
void cbuff_u64__free(cbuff_u64_t *cbuff);
i8 cbuff_u64__enqueue(cbuff_u64_t *cbuff, u64 val);
i8 cbuff_u64__dequeue(cbuff_u64_t *cbuff, u64 *val);

void cbuff_u64__print(cbuff_u64_t *cbuff);
void cbuff_u64__print_stat(cbuff_u64_t *cbuff);

