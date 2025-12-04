from typing import TextIO

from loguru import logger


def parse_input(f: TextIO) -> list[list[int]]:
    grid = []
    for line in f:
        row = []
        for char in line.strip():
            match char:
                case '@':
                    digit = 1
                case '.':
                    digit = 0
                case _:
                    raise ValueError(f"Input must contain only '@' or '.'. Given: {char}")
            row.append(digit)
        grid.append(row)
    return grid

def count_surrounding(grid: list[list[int]], x: int, y: int) -> int:
    count = 0
    for dy in [-1, 0, 1]:
        for dx in [-1, 0, 1]:
            if dx == 0 and dy == 0:
                continue
            fx = x + dx
            fy = y + dy
            if not 0 <= fx < len(grid[0]) or not 0 <= fy < len(grid):
                continue
            assert grid[fy][fx] in [0,1]
            count += grid[fy][fx]
    return count

def iter_movable(grid: list[list[int]], remove: bool = False) -> int:
    count = 0
    for i in range(len(grid)):
        for j in range(len(grid[0])):
            if grid[i][j] == 1:
                logger.debug(f"Movable? {i=} - {j=}")
                if count_surrounding(grid, j, i) < 4:
                    count += 1
                    if remove:
                        grid[i][j] = 0
    return count

def remove_movable(grid: list[list[int]]) -> int:
    count = 0
    while removed := iter_movable(grid, remove=True):
        logger.info(f"Removed {removed}")
        count += removed
    return count


def part1(f: TextIO) -> int:
    grid = parse_input(f)
    return iter_movable(grid)

def part2(f: TextIO) -> int:
    grid = parse_input(f)
    return remove_movable(grid)

