#include "aoc.h"
#include <_stdio.h>
#include <bstd/types.h>

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>


typedef struct {
    i32 a, b, c, d;
} computer_t;

static i32 *reg_ptr(computer_t *comp, i32 reg) {
    switch (reg) {
    case 'a':
        return &comp->a;
        break;
    case 'b':
        return &comp->b;
        break;
    case 'c':
        return &comp->c;
        break;
    case 'd':
        return &comp->d;
        break;
    default:
        exit(EXIT_FAILURE);
    }
}

typedef enum {
    CPY_INT,
    CPY_REG,
    INC,
    DEC,
    JNZ_INT,
    JNZ_REG,
} instruction_e;

typedef struct {
    instruction_e type;
    i32 x, y;
} instruction_t;

typedef struct {
    i32 n_instructions;
    i32 inst_ptr;
    instruction_t *instructions;
} program_t;

static void load_program(program_t *prog, FILE *f) {
    char line[256];
    prog->n_instructions = 0;
    while (fgets(line, sizeof(line), f) != NULL) {
        prog->n_instructions++;
    }

    prog->inst_ptr = 0;
    prog->instructions = malloc(
        prog->n_instructions * sizeof(*prog->instructions)
    );
    rewind(f);

    for (i32 i = 0; i < prog->n_instructions; i++) {
        char op[4], x[16], y[16];
        fscanf(f, "%3s %15s", op, x);
        i32 x_is_reg = x[0] >= 'a' && x[0] <= 'd' && x[1] == '\0';
        instruction_t inst = {
            .x = x_is_reg ? x[0] : atoi(x),
        };

        switch (op[0]) {
        case 'c':
            fscanf(f, "%15s", y);
            inst.type = x_is_reg ? CPY_REG : CPY_INT;
            inst.y = y[0];
            break;
        case 'i':
            inst.type = INC;
            break;
        case 'd':
            inst.type = DEC;
            break;
        case 'j':
            fscanf(f, "%15s", y);
            inst.type = x_is_reg ? JNZ_REG : JNZ_INT;
            inst.y = atoi(y);
            break;
        }
        prog->instructions[i] = inst;
    }
}

static void free_program(program_t *prog) {
    free(prog->instructions);
    prog->instructions = NULL;
    prog->n_instructions = 0;
    prog->inst_ptr = 0;
}

static void run_instruction(computer_t *comp, program_t *prog) {
    instruction_t inst = prog->instructions[prog->inst_ptr];
    i32 *src, *dst;
    switch (inst.type) {
    case CPY_INT:
        dst = reg_ptr(comp, inst.y);
        *dst = inst.x;
        break;
    case CPY_REG:
        src = reg_ptr(comp, inst.x);
        dst = reg_ptr(comp, inst.y);
        *dst = *src;
        break;
    case INC:
        dst = reg_ptr(comp, inst.x);
        (*dst)++;
        break;
    case DEC:
        dst = reg_ptr(comp, inst.x);
        (*dst)--;
        break;
    case JNZ_INT:
        if (inst.x != 0) prog->inst_ptr += inst.y - 1;
        break;
    case JNZ_REG:
        src = reg_ptr(comp, inst.x);
        if (*src != 0) prog->inst_ptr += inst.y - 1;
        break;
    default:
        exit(EXIT_FAILURE);
    }
    prog->inst_ptr++;
}

static void run_program(computer_t *comp, program_t *prog) {
    while (prog->inst_ptr >= 0 && prog->inst_ptr < prog->n_instructions) {
        run_instruction(comp, prog);
    }
}

static i64 part1(FILE *input) {
    computer_t comp = { 0 };
    program_t prog;
    load_program(&prog, input);
    run_program(&comp, &prog);
    free_program(&prog);
    return comp.a;
}

static i64 part2(FILE *input) {
    computer_t comp = { 0 };
    comp.c = 1;

    program_t prog;
    load_program(&prog, input);
    run_program(&comp, &prog);
    free_program(&prog);

    return comp.a;
}

const aoc_day day12 = {
    .part1 = part1,
    .part2 = part2,
};
