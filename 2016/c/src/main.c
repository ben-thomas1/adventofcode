#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "days.h"

static void usage(const char *prog) {
    fprintf(stderr, "Usage: %s dayN part input_file\n", prog);
    exit(EXIT_FAILURE);
}

int main(int argc, char **argv) {
    if (argc != 4) {
        usage(argv[0]);
    }

    if (strncmp(argv[1], "day", 3) != 0) {
        usage(argv[0]);
    }

    int day = atoi(argv[1] + 3);
    int part = atoi(argv[2]);

    const aoc_day *d = get_day(day);
    if (!d) {
        fprintf(stderr, "Unknown day %d\n", day);
        return EXIT_FAILURE;
    }

    FILE *f = fopen(argv[3], "r");
    if (!f) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    int64_t result;
    if (part == 1) {
        result = d->part1(f);
    } else if (part == 2) {
        result = d->part2(f);
    } else {
        usage(argv[0]);
        return EXIT_FAILURE;
    }
    
    printf("%lld\n", (long long)result);

    fclose(f);
    return EXIT_SUCCESS;
}
