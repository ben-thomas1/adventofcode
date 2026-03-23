#include "aoc.h"
#include "std/dynarr/dynarr_i8.h"
#include "util/file.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>


#define N_CHARS         26
#define LEN_CHECKSUM    5


void count_chars(char **data, int32_t *counts) {
    // Change this condition to just **data < '0'
    while ((**data >= 'a' && **data <= 'z') || **data == '-') {
        int32_t idx = *((*data)++) - 'a';
        counts[idx]++;
    }
}

int32_t parse_sector(char **data) {
    int32_t val = 0;
    while (**data >= '0' && **data <= '9') {
        val *= 10;
        val += (**data - '0');
        (*data)++;
    }
    return val;
}

void parse_checksum(char **data, int8_t *checksum) {
    (*data)++;
    for (int32_t i = 0; i < LEN_CHECKSUM; i++) {
        checksum[i] = *((*data)++);
    }
    *data += 2;
}

void find_top_chars(int32_t *counts, int8_t *top_chars) {
    int32_t maxval, maxidx;
    for (int32_t i = 0; i < LEN_CHECKSUM; i++) {
        maxval = 0;
        maxidx = -1;
        for (int32_t j = 0; j < N_CHARS; j++) {
            if (counts[j] > maxval) {
                maxval = counts[j];
                maxidx = j;
            }
        }
        top_chars[i] = maxidx + 'a';
        counts[maxidx] = 0;
    }
}

int8_t valid_room(int32_t *counts, int8_t *checksum) {
    int8_t top_chars[LEN_CHECKSUM] = { 0 };
    find_top_chars(counts, top_chars);
    for (int32_t i = 0; i < LEN_CHECKSUM; i++) {
        if (top_chars[i] != checksum[i]) {
            return 0;
        }
    }
    return 1;
}

static int64_t part1(FILE *input) {
    char *data = read_file(input);
    char *tofree = data;

    int32_t counts[N_CHARS] = { 0 };
    int32_t sector_id;
    int8_t checksum[LEN_CHECKSUM];

    int64_t sum = 0;

    while (*data != '\0') {
        count_chars(&data, counts);
        sector_id = parse_sector(&data);
        parse_checksum(&data, checksum);

        if (valid_room(counts, checksum)) {
            sum += (int64_t)sector_id;
        }
        memset(&counts, 0, N_CHARS * sizeof(int32_t));
    }
    free(tofree);
    return sum;
}

// Part 2

typedef struct {
    dynarr_i8_t name;
    int32_t sector_id;
    int8_t checksum[LEN_CHECKSUM];
} room_t;


int32_t parse_raw_name(char *data, dynarr_i8_t *raw_name) {
    int32_t i = 0;
    while ((*data >= 'a' && *data <= 'z') || *data == '-') {
        dynarr_i8__append(raw_name, *data++);
        i++;
    }
    return i;
}

int32_t parse_sector_id(char *data, int32_t *sector_id) {
    char *base = data;
    int32_t val = 0;
    while (*data >= '0' && *data <= '9') {
        val *= 10;
        val += (*data++ - '0');
    }
    *sector_id = val;
    return data - base;
}

int32_t parse_checksum2(char *data, int8_t checksum[LEN_CHECKSUM]) {
    for (int32_t i = 0; i < LEN_CHECKSUM; i++) {
        checksum[i] = *data++;
    }
    return LEN_CHECKSUM;
}

int32_t parse_room(char *data, room_t *room) {
    int32_t len_name, len_sector_id, len_checksum;
    len_name = parse_raw_name(data, &room->name);
    data += len_name;
    len_sector_id = parse_sector_id(data, &room->sector_id);
    data += len_sector_id + 1; // +1 skips [
    len_checksum = parse_checksum2(data, room->checksum);
    data += len_checksum + 1; // =1 skips ]
    return len_name + len_sector_id + len_checksum + 2;
}

void decode_raw_name(room_t *room) {
    int8_t shift;
    shift = room->sector_id % 26;

    for (size_t i = 0; i < room->name.len; i++) {
        int8_t c = room->name.arr[i];
        if (c >= 'a' && c <= 'z') {
            c -= ('a' - shift);
            c %= 26;
            c += 'a';
            room->name.arr[i] = c;
        }
    }
    return;
}

int8_t str__startswith(dynarr_i8_t str, dynarr_i8_t prefix) {
    if (str.len <= prefix.len) return 0;
    for (size_t i = 0; i < prefix.len; i++) {
        if (str.arr[i] != prefix.arr[i]) return 0;
    }
    return 1;
}

static int64_t part2(FILE *input) {
    char *data = read_file(input);
    int32_t len_room;
    room_t room;
    dynarr_i8__init(&room.name);

    dynarr_i8_t prefix;
    dynarr_i8__init(&prefix);
    dynarr_i8__append_str(&prefix, "north");
    while (*data != '\0') {
        len_room = parse_room(data, &room);
        data += len_room + 1; // +1 for newline
        decode_raw_name(&room);

        if (str__startswith(room.name, prefix)) {
            for (size_t i = 0; i < room.name.len; i++) {
                printf("%c", room.name.arr[i]);
            }
            printf(" %d\n", room.sector_id);
        }
        room.name.len = 0;
    }
    return -1;
}

const aoc_day day04 = {
    .part1 = part1,
    .part2 = part2,
};
