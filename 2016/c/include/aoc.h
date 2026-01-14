#pragma once

#include <stdio.h>
#include <stdint.h>

typedef int64_t (*aoc_part_fn)(FILE *input);

typedef struct {
    aoc_part_fn part1;
    aoc_part_fn part2;
} aoc_day;
