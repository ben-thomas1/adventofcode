#include <bstd/hset/hset_std.h>

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>


int main(int argc, char *argv[]) {
    b_hset_u64_t set;
    b_hset_u64_t *set_p = &set;
    b_hset_u64_init(set_p, 16);
    for (uint64_t i = 0; i < 36; i++) {
        b_hset_u64_insert(set_p, i);
        // b_da_u64_print(da_p);
        // printf("len: %ld, cap: %ld\n\n", da.len, da.cap);
    }
    b_hset_u64_print(set_p);

    int contains_20 = b_hset_u64_contains(set_p, 20);
    if (contains_20) {
        printf("Contains 20\n");
    } else {
        printf("Does not contain 20\n");
    }

    b_hset_u64_remove(set_p, 16);
    b_hset_u64_remove(set_p, 17);
    b_hset_u64_remove(set_p, 18);
    b_hset_u64_remove(set_p, 32);
    b_hset_u64_remove(set_p, 100);
    b_hset_u64_print(set_p);
    // BSTD MISSING: b_hset_u64 has no print_extended equivalent.
    b_hset_u64_print_stat(set_p);

    return 0;
}
