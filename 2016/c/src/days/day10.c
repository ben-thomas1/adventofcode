#include "aoc.h"
#include <bstd/types.h>
#include "util/file.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOT_MAX 256
#define IN_MAX 256
#define OUT_MAX 32

#define TARGET_LO 17
#define TARGET_HI 61

typedef struct {
    i32 val;
    i32 dest;
} input_t;

typedef enum {
    DEST_OUTPUT,
    DEST_BOT,
} dest_e;

typedef struct {
    dest_e lo_type;
    dest_e hi_type;
    i32 lo_idx;
    i32 hi_idx;
} rule_t;

typedef struct {
    i32 n_chips;  // number of held chips
    i32 chips[2]; // values of helh chips
    rule_t rule;  // where to pass chips when full
    i8 rule_defined;
} bot_t;

typedef struct {
    i32 compare_bot;        // bot that compared TARGET_LO with TARGET_HI (part 1)
    i32 outputs[OUT_MAX];   // chip value in each output bin (part 2)
} sim_result_t;

[[maybe_unused]]
static void print_bot(bot_t bot) {
    printf(
        "n: %d, chips: [%d %d], rule: lo -> %s %d, hi -> %s %d\n",
        bot.n_chips, bot.chips[0], bot.chips[1],
        bot.rule.lo_type == DEST_BOT ? "bot" : "out", bot.rule.lo_idx,
        bot.rule.hi_type == DEST_BOT ? "bot" : "out", bot.rule.hi_idx
    );
}

// value 5 goes to bot 2
static void parse_input(char *line, input_t *inpt, i32 lineno) {
    i32 val, bot_idx;
    if (sscanf(line, "value %d goes to bot %d", &val, &bot_idx) != 2) {
        fprintf(stderr, "Failed to parse input on line %d\n", lineno);
        exit(EXIT_FAILURE);
    }
    inpt->val = val;
    inpt->dest = bot_idx;
}

// bot 2 gives low to bot 1 and high to bot 0
static i32 parse_rule(char *line, rule_t *rule, i32 lineno) {
    i32 src, lo, hi;
    char lo_type[8], hi_type[8];
    if (sscanf(line,
               "bot %d gives low to %7s %d and high to %7s %d",
               &src, lo_type, &lo, hi_type, &hi) != 5) {
        fprintf(stderr, "Failed to parse rule on line: %d\n", lineno);
        exit(EXIT_FAILURE);
    }
    if (strcmp(lo_type, "bot") == 0) {
        rule->lo_type = DEST_BOT;
    } else if (strcmp(lo_type, "output") == 0) {
        rule->lo_type = DEST_OUTPUT;
    } else {
        fprintf(stderr, "Destination must be one of {bot, output}. Given: %s\n", lo_type);
        exit(EXIT_FAILURE);
    }
    if (strcmp(hi_type, "bot") == 0) {
        rule->hi_type = DEST_BOT;
    } else if (strcmp(hi_type, "output") == 0) {
        rule->hi_type = DEST_OUTPUT;
    } else {
        fprintf(stderr, "Destination must be one of {bot, output}. Given: %s\n", hi_type);
        exit(EXIT_FAILURE);
    }
    rule->lo_idx = lo;
    rule->hi_idx = hi;
    return src;
}

static void propagate_chip(bot_t *bots, i32 *outputs, i32 val, i32 dest, i32 *compare_bot) {
    bot_t *bot = &bots[dest];
    bot->chips[bot->n_chips++] = val;
    if (bot->n_chips >= 2) {
        if (bot->chips[0] > bot->chips[1]) {
            i32 tmp = bot->chips[0];
            bot->chips[0] = bot->chips[1];
            bot->chips[1] = tmp;
        }
        if (bot->chips[0] == TARGET_LO && bot->chips[1] == TARGET_HI) {
            *compare_bot = dest;
        }
        switch (bot->rule.lo_type) {
        case DEST_BOT:
            propagate_chip(bots, outputs, bot->chips[0], bot->rule.lo_idx, compare_bot);
            break;
        case DEST_OUTPUT:
            outputs[bot->rule.lo_idx] = bot->chips[0];
            break;
        }
        switch (bot->rule.hi_type) {
        case DEST_BOT:
            propagate_chip(bots, outputs, bot->chips[1], bot->rule.hi_idx, compare_bot);
            break;
        case DEST_OUTPUT:
            outputs[bot->rule.hi_idx] = bot->chips[1];
            break;
        }
        bot->n_chips = 0;
    }
}

static sim_result_t simulate(FILE *input) {
    bot_t bots[BOT_MAX] = { 0 };
    input_t inputs[IN_MAX];
    i32 n_inputs = 0;
    sim_result_t result = { .compare_bot = -1, .outputs = { 0 } };

    char *line = NULL;
    ssize_t n;
    size_t cap = 0;
    i32 lineno = 0;

    // parse file into bots & inputs
    while ((n = getline(&line, &cap, input)) != -1) {
        if (n > 0 && line[n - 1] == '\n') {
            line[--n] = '\0';
        }
        switch (line[0]) {
        case 'v':
            parse_input(line, &inputs[n_inputs++], lineno);
            break;
        case 'b':
            rule_t rule;
            i32 idx = parse_rule(line, &rule, lineno);
            if (bots[idx].rule_defined != 0) {
                fprintf(stderr, "Parse error on line %d: Bot %d rule already defined\n", lineno, idx);
                exit(EXIT_FAILURE);
            }
            bots[idx].rule = rule;
            bots[idx].rule_defined = 1;
            break;
        }
        lineno++;
    }
    free(line);

    for (i32 i = 0; i < n_inputs; i++) {
        propagate_chip(bots, result.outputs, inputs[i].val, inputs[i].dest, &result.compare_bot);
    }

    return result;
}

static i64 part1(FILE *input) {
    return simulate(input).compare_bot;
}

static i64 part2(FILE *input) {
    sim_result_t result = simulate(input);
    return (i64)result.outputs[0] * result.outputs[1] * result.outputs[2];
}

const aoc_day day10 = {
    .part1 = part1,
    .part2 = part2,
};
