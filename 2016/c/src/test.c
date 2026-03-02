#include "std/hset/hset_u64.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>


int main(int argc, char *argv[]) {
    hset_u64_t set;
    hset_u64_t *set_p = &set;
    hset_u64__init(set_p, 16);
    for (uint64_t i = 0; i < 36; i++) {
        hset_u64__insert(set_p, i);
        // dynarr_u64__print(da_p);
        // printf("len: %ld, cap: %ld\n\n", da.len, da.cap);
    }
    hset_u64__print(set_p);

    int contains_20 = hset_u64__contains(set_p, 20);
    if (contains_20) {
        printf("Contains 20\n");
    } else {
        printf("Does not contain 20\n");
    }

    hset_u64__remove(set_p, 16);
    hset_u64__remove(set_p, 17);
    hset_u64__remove(set_p, 18);
    hset_u64__remove(set_p, 32);
    hset_u64__remove(set_p, 100);
    hset_u64__print(set_p);
    hset_u64__print_extended(set_p);
    hset_u64__print_stat(set_p);

    return 0;
}
