from typing import TextIO, Generator
from enum import Enum
from functools import reduce

from rich import print
from pydantic import BaseModel


class Op(Enum):
    ADD = '+'
    MUL = '*'
    NUL = ' '

class Problem(BaseModel):
    op: Op
    args: list[int]


def parse_input(f: TextIO) -> Generator[Problem]:
    data = [line.strip().split() for line in f]
    for problem in zip(*data):
        op = Op(problem[-1])
        args = list(map(int, problem[:-1]))
        yield Problem(op=op, args=args)

def resolve_problem(prob: Problem):
    match prob.op:
        case Op.ADD:
            return sum(prob.args)
        case Op.MUL:
            return reduce(lambda x, y: x*y, prob.args, 1)
        case _:
            raise ValueError

def part1(f: TextIO) -> int:
    inpt = parse_input(f)
    return sum(map(resolve_problem, inpt))


def parse_input_pt2(f: TextIO) -> Generator[tuple[Op, int] | None]:
    lines = [list(line.rstrip('\n')) for line in f]
    for *args, op in zip(*lines):
        num = ''.join(args).strip()
        if num:
            yield Op(op), int(num)
        else:
            yield None

def pt2_to_problem(gen: Generator[tuple[Op, int] | None]) -> Generator[Problem]:
    try:
        while True:
            op, num = next(gen)
            args = [num]
            while (tmp := next(gen)) is not None:
                _, num = tmp
                args.append(num)
            yield Problem(op=op, args=args)
    except StopIteration:
        yield Problem(op=op, args=args)
        

def part2(f: TextIO) -> int:
    inpt = parse_input_pt2(f)
    problems = pt2_to_problem(inpt)
    return sum(map(resolve_problem, problems))

