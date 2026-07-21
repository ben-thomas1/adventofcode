#include "aoc.h"
#include <bstd/types.h>
#include "util/file.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct {
    i32 len;
    char *data;
} str_t;

static str_t parse_line(char *data) {
    str_t slice;
    slice.data = data;
    while (*data != '\n' && *data != '\0') {
        data++;
    }
    slice.len = data - slice.data;
    return slice;
}

i32 valid_quad(char *data) {
    if (   (data[0] < 'a') || (data[0] > 'z')
        || (data[1] < 'a') || (data[1] > 'z')
        || (data[0] != data[3])
        || (data[1] != data[2])
        || (data[0] == data[1])
    ) {
        return 0;
    }
    return 1;
}

i32 valid_ipv7(str_t line) {
    i8 in_brackets = 0;
    i8 found = 0;
    for (i32 i = 0; i < line.len - 3; i++) {
        switch (line.data[i]) {
        case '[':
            in_brackets = 1;
            break;
        case ']':
            in_brackets = 0;
            break;
        default:
            i8 q = valid_quad(line.data + i);
            if (q) {
                if (in_brackets) return 0;
                found = 1;
            }
            break;
        }
    }
    return found;
}

static int64_t part1(FILE *input) {
    char *data, *tofree;
    str_t line;
    i32 count = 0;

    read_file(input, (u8 **)&data);
    tofree = data;

    while (*data != '\0') {
        line = parse_line(data);
        count += valid_ipv7(line);
        data += line.len + 1;
    }
    free(tofree);
    return count;
}



size_t parse_until_char(char *line, char terminal, char *dest, i32 *len) {
    i32 i = 0;
    while ((*line != terminal) && (*line != '\0')) {
        *dest++ = *line++;
        i++;
    }
    *len = i;
    return i;
}

i8 read_line(char *data, str_t *line, size_t *pos) {
    line->len = 0;

    while (data[*pos] == '\n') {
        (*pos)++;
    }
    if (data[*pos] == '\0') {
        return 0;
    }

    while ((data[*pos] != '\n') && (data[*pos] != '\0')) {
        line->data[line->len++] = data[(*pos)++];
    }
    line->data[line->len] = '\0';
    return 1;
}

typedef u32 net_count_t[26];

void zero_counts(net_count_t counts) {
    for (i32 i = 0; i < 26; i++) counts[i] = 0;
}

i8 valid_tri(char *c) {
    if (   (c[0] < 'a') || (c[0] > 'z')
        || (c[1] < 'a') || (c[1] > 'z')
        || (c[0] != c[2])
        || (c[0] == c[1])
    ) {
        return 0;
    }
    return 1;
}

void add_count(net_count_t net_count, char c_bounds, char c_middle) {
    net_count[c_bounds - 'a'] |= (1 << (c_middle - 'a'));
}

void parse_to_counts(str_t line, net_count_t snet_count, net_count_t hnet_count) {
    i8 in_brackets = 0;
    for (i32 i = 0; i < line.len - 2; i++) {
        switch (line.data[i]) {
        case '[':
            in_brackets = 1;
            break;
        case ']':
            in_brackets = 0;
            break;
        default:
            i8 t = valid_tri(line.data + i);
            if (t) {
                if (in_brackets) {
                    add_count(hnet_count, line.data[i], line.data[i+1]);
                } else {
                    add_count(snet_count, line.data[i], line.data[i+1]);
                }
            }
            break;
        }
    }
}

i8 supports_ssl(net_count_t snet_counts, net_count_t hnet_counts) {
    for (i32 i = 0; i < 26; i++) {
        for (i32 j = 0; j < 26; j++) {
            if (((snet_counts[i] >> j) & 1) && ((hnet_counts[j] >> i) & 1)) {
                return 1;
            }
        }
    }
    return 0;
}

static int64_t part2(FILE *input) {
    u8 *tofree;
    read_file(input, &tofree);
    char *data = (char *)tofree;

    size_t pos = 0;
    char linebuf[1024];
    str_t line;
    line.data = linebuf;
    line.len = 0;
    net_count_t snet_counts, hnet_counts;
    
    i32 support_ssl = 0;
    while (read_line(data, &line, &pos) != 0) {
        zero_counts(snet_counts);
        zero_counts(hnet_counts);
        parse_to_counts(line, snet_counts, hnet_counts);
        if (supports_ssl(snet_counts, hnet_counts)) {
            support_ssl++;
            // printf("%.*s - SUPPORTED\n", line.len, line.data);
        }
    }
    free(tofree);
    return support_ssl;
}

const aoc_day day07 = {
    .part1 = part1,
    .part2 = part2,
};
