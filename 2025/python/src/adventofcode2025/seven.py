from typing import TextIO
from enum import Enum
from functools import cache

from loguru import logger



def render_grid(grid: list[list[str]], point: tuple[int, int] = None) -> None:
    if point:
        y, x = point
        tmp = grid[y][x]
        grid[y][x] = "X"
    logger.debug('='*len(grid[0]))
    for row in grid:
        logger.debug(f"{''.join(map(str, row))}")
    logger.debug('='*len(grid[0]))
    if point:
        grid[y][x] = tmp

def parse_grid(f: TextIO) -> list[list[str]]:
    grid = []
    for line in f:
        row = []
        for char in line.strip():
            row.append(char)
        grid.append(row)
    render_grid(grid)
    return grid

def step(above: list[str], row: list[str]) -> int:
    assert len(above) == len(row)
    count = 0
    for i in range(len(row)):
        if above[i] in ['|', 'S']:
            match row[i]:
                case '.':
                    row[i] = '|'
                case '^':
                    count += 1
                    if i-1 >= 0 and row[i-1] == '.':
                        row[i-1] = '|'
                    if i+1 < len(row) and row[i+1] == '.':
                        row[i+1] = '|'
    return count

def run_sim(grid: list[list[str]]) -> int:
    count = 0
    for i, (above, below) in enumerate(zip(grid[:-1], grid[1:])):
        splits = step(above, below)
        count += splits
        logger.info(f"Level {i}: {splits=}")
        render_grid(grid)
    return count

def part1(f: TextIO) -> int:
    grid = parse_grid(f)
    count = run_sim(grid)
    return count

def find_source(row: list[str]) -> int:
    for i, tile in enumerate(row):
        if tile == 'S':
            return i
    raise ValueError("No source in row")

def count_paths(grid: list[list[str]], start: tuple[int, int]) -> int:
    @cache
    def _count_paths(start: tuple[int, int]) -> int:
        y, x = start
        logger.debug(f"({x=}, {y=}) - {grid[y][x]=}")
        render_grid(grid, point=(y,x))
        if y == len(grid)-1:
            return 1
        if not 0 <= x < len(grid[0]):
            return 0
        match grid[y][x]:
            case '.' | 'S':
                return _count_paths((y+1, x))
            case '^':
                a = _count_paths((y, x-1))
                b = _count_paths((y, x+1))
                logger.info(f"Merging counts: {a=} + {b=} = {a+b}")
                return a + b
            case _:
                raise RuntimeError("Should not be possible to reach here.")
    return _count_paths(start)
    

def part2(f: TextIO) -> int:
    grid = parse_grid(f)
    start_x = find_source(grid[0])
    paths = count_paths(grid, (0, start_x))
    return paths
