#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aoc.h"
#include "util/file.h"
#include "util/cstring.h"

typedef enum _Heading {
    NORTH = 0,
    WEST  = 1,
    SOUTH = 2,
    EAST  = 3,
} Heading;

typedef enum _Turn {
    LEFT,
    RIGHT,
} Turn;

typedef struct _player {
    Heading heading;
    int x;
    int y;
} player_t;

void player_update(player_t *player, Turn turn, unsigned int amount) {
    if (turn == LEFT) {
        player->heading = (player->heading + 1) % 4;
    } else {
        player->heading = (player->heading - 1) % 4;
    };
    
    switch (player->heading) {
    case NORTH:
        player->y += amount;
        break;
    case WEST:
        player->x -= amount;
        break;
    case SOUTH:
        player->y -= amount;
        break;
    case EAST:
        player->x += amount;
        break;
    };
}

static int64_t part1(FILE *input) {
    cstring_t s;
    cstr_t str, token;
    {
        char *data = read_file(input);
        s = cstring_from_ptr(data);
        str = cstring_to_cstr(&s);
    }
    player_t player = { 0 };
    while ((token = next_whitespace_token(&str)).len != 0) {
        // Calculate consumed BEFORE modifying token.len
        size_t offset_to_token = token.data - str.data;
        size_t original_token_len = token.len;

        // Remove trailing commas - check len > 0 to avoid buffer underflow
        while (token.len > 0 && token.data[token.len-1] == ',') {
            token.len--;
        };
        cstring_print(token);
        printf("Turn: %c :: ", token.data[0]);
        Turn turn;
        if (token.data[0] == 'L') {
            turn = LEFT;
        } else {
            turn = RIGHT;
        }
        token.data++;
        token.len--;
        unsigned int amount = cstr_to_int(token);
        printf("dist: %d\n", amount);
        
        player_update(&player, turn, amount);
        printf("Heading: %d, x: %d, y: %d\n\n", player.heading, player.x, player.y);

        // Update both data pointer AND length to maintain bounds checking
        // Use original_token_len since that's what we need to skip
        size_t consumed = offset_to_token + original_token_len;

        // Advance the string past the token we just processed
        str.data = str.data + consumed;
        str.len = str.len - consumed;
    };

    cstring_free(&s);
    return abs(player.x) + abs(player.y);
}

static int64_t part2(FILE *input) {
    char *data = read_file(input);
    free(data);
    return -1;
}

const aoc_day day01 = {
    .part1 = part1,
    .part2 = part2,
};
