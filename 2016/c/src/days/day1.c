#include "aoc.h"

#include <bstd/hset/hset_std.h>
#include "util/file.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>


#define HS_N_BUCKETS 16


typedef enum cardinal {
    NORTH = 0,
    EAST  = 1,
    SOUTH = 2,
    WEST  = 3,
} cardinal;

typedef struct player_t {
    cardinal facing;
    int32_t x;
    int32_t y;
} player_t;

typedef struct move_t {
    uint8_t dir;
    uint32_t dist;
} move_t;

void player_turn(player_t *player, char dir) {
    int turn;
    if (dir == 'L') {
        turn = -1;
    } else if (dir == 'R') {
        turn = 1;
    } else {
        exit(1);
    }
    player->facing = (player->facing + turn + 4) % 4;
}

void player_jump(player_t *player, move_t move) {
    switch (player->facing) {
    case NORTH:
        player->y += move.dist;
        break;
    case SOUTH:
        player->y -= move.dist;
        break;
    case EAST:
        player->x += move.dist;
        break;
    case WEST:
        player->x -= move.dist;
        break;
    }
}

uint64_t player_walk(player_t *player, b_hset_u64_t *visited, uint32_t dist) {
    uint64_t coords;
    for (size_t i = 0; i < dist; i++) {
        switch (player->facing) {
        case NORTH:
            player->y++;
            break;
        case SOUTH:
            player->y--;
            break;
        case EAST:
            player->x++;
            break;
        case WEST:
            player->x--;
            break;
        }
        coords = ((uint64_t)player->x << 32) + player->y;
        if (b_hset_u64_insert(visited, coords) == B_ERR_EXISTS) {
            return coords;
       }
    }
    return 0; // Broken if first crossing point is (0,0). Oh well...
}

void update_player(player_t *player, move_t move) {
    player_turn(player, move.dir);
    player_jump(player, move);
}

uint64_t update_player_walk(player_t *player, b_hset_u64_t *visited, move_t move) {
    player_turn(player, move.dir);
    return player_walk(player, visited, move.dist);
}

static int64_t part1(FILE *input) {
    move_t move;
    player_t player = {0};

    u8 *data;
    read_file(input, &data);
    u8 *tofree = data;
    // printf("%s\n", data);

    int i = 0;
    while (1) {
        sscanf((char *)data, "%c%u", &move.dir, &move.dist);
        printf("%d: %c (%u)\n", i, move.dir, move.dist);
        while (*data != ',' && *data != '\0') {
            data++;
        }
        if (*data == ',') {
            data += 2;
        } else {
            break;
        }
        update_player(&player, move);
        printf("Facing: %d, x: %d, y: %d\n\n", player.facing, player.x, player.y);
        i++;
    }
    update_player(&player, move);
    printf("x: %d, y: %d\n", player.x, player.y);
    int64_t final_dist = abs(player.x) + abs(player.y);
    free(tofree);
    return final_dist;
}

static int64_t part2(FILE *input) {
    move_t move;
    player_t player = {0};
    uint64_t crossing_coords;

    b_hset_u64_t hs;
    b_hset_u64_t *hs_p = &hs;
    b_hset_u64_init(hs_p, HS_N_BUCKETS);

    u8 *data;
    read_file(input, &data);
    u8 *tofree = data;
    // printf("%s\n", data);

    int i = 0;
    while (1) {
        sscanf((char *)data, "%c%u", &move.dir, &move.dist);
        printf("%d: %c (%u)\n", i, move.dir, move.dist);
        while (*data != ',' && *data != '\0') {
            data++;
        }
        if (*data == ',') {
            data += 2;
        } else {
            break;
        }
        if ((crossing_coords = update_player_walk(&player, hs_p, move))) {
            break;
        }
        printf("Facing: %d, x: %d, y: %d\n\n", player.facing, player.x, player.y);
        i++;
    }
    int64_t final_dist = abs(player.x) + abs(player.y);
    b_hset_u64_print_stat(hs_p);
    b_hset_u64_free(hs_p);
    free(tofree);
    return final_dist;
}

const aoc_day day01 = {
    .part1 = part1,
    .part2 = part2,
};
