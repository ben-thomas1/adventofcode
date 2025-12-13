from typing import TextIO, Self

import numpy as np
from pydantic import BaseModel
from loguru import logger


class Vec2(BaseModel):
    x: int
    y: int

    @classmethod
    def new(cls, x: int, y: int) -> Self:
        return cls(x=x, y=y)

class Shape(BaseModel):
    id: int
    shape: list[list[int]]

class Problem(BaseModel):
    dim: Vec2
    counts: list[int]
    

def parse(f: TextIO) -> tuple[list[Shape], list[Problem]]:
    data = f.read()
    shapes = []
    problems = []
    *raw_shapes, raw_problems = data.strip().split("\n\n")
    for line in raw_shapes:
        i, d = line.split(':')
        i = int(i)
        shape = list(map(
            lambda x: list(map(lambda y: int(y=='#'), x.strip())),
            d.strip().split('\n'),
        ))
        shapes.append(Shape(id=i, shape=shape))
    for line in raw_problems.split('\n'):
        d, c = line.split(':')
        dim = Vec2.new(*map(int, d.split('x')))
        counts = list(map(int, c.strip().split()))
        problems.append(Problem(dim=dim, counts=counts))
    return shapes, problems

def is_packable(prob: Problem) -> bool:
    n_shapes = sum(prob.counts)
    n_9x9 = (prob.dim.x // 3) * (prob.dim.y // 3)
    return n_9x9 >= n_shapes

def solve1(shapes: list[Shape], problems: list[Problem]) -> int:
    count = 0
    for prob in problems:
        count += int(is_packable(prob))
    return count

def part1(f: TextIO) -> int:
    logger.info("Calling AOC2025 day twelve, part 1")
    shapes, probs = parse(f)
    for shape in shapes:
        logger.debug(shape)
    for prob in probs:
        logger.debug(prob)
    count = solve1(shapes, probs)
    return count

def part2(f: TextIO) -> int:
    logger.info("Calling AOC2025 day twelve, part 2")
    data = parse(f)
    return 0

