#include "days.h"

extern const aoc_day day01;
extern const aoc_day day02;
extern const aoc_day day03;
extern const aoc_day day04;
extern const aoc_day day05;
extern const aoc_day day06;
extern const aoc_day day07;
extern const aoc_day day08;
extern const aoc_day day09;
extern const aoc_day day10;
extern const aoc_day day11;
extern const aoc_day day12;
extern const aoc_day day13;
extern const aoc_day day14;
extern const aoc_day day15;
extern const aoc_day day16;
extern const aoc_day day17;
extern const aoc_day day18;
extern const aoc_day day19;
extern const aoc_day day20;
extern const aoc_day day21;
extern const aoc_day day22;
extern const aoc_day day23;
extern const aoc_day day24;
extern const aoc_day day25;

const aoc_day *get_day(int day) {
    switch (day) {
        case  1: return &day01;
        case  2: return &day02;
        case  3: return &day03;
        // case  4: return &day04;
        // case  5: return &day05;
        // case  6: return &day06;
        // case  7: return &day07;
        // case  8: return &day08;
        // case  9: return &day09;
        // case 10: return &day10;
        // case 11: return &day11;
        // case 12: return &day12;
        // case 13: return &day13;
        // case 14: return &day14;
        // case 15: return &day15;
        // case 16: return &day16;
        // case 17: return &day17;
        // case 18: return &day18;
        // case 19: return &day19;
        // case 20: return &day20;
        // case 21: return &day21;
        // case 22: return &day22;
        // case 23: return &day23;
        // case 24: return &day24;
        // case 25: return &day25;
        default: return NULL;
    }
}
