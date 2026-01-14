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
        default: return NULL;
    }
}
