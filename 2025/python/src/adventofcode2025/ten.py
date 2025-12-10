from typing import TextIO
from itertools import combinations_with_replacement
from concurrent.futures import ThreadPoolExecutor

import numpy as np
from scipy.optimize import milp, Bounds, LinearConstraint
from loguru import logger


def parse(line: str) -> tuple[list[bool], list[list[int]], list[int]]:
    target1, *buttons, target2 = line.split()
    target1 = list(map(lambda x: x == '#', target1.strip('[]')))
    target2 = list(map(int, target2.strip('}{').split(',')))
    buttons = list(map(
        lambda x: list(map(int, x.strip('()').split(','))),
        buttons,
    ))
    return target1, buttons, target2

def solve1(target: list[bool], buttons: list[list[int]]) -> int:
    i = 1
    while True:
        for comb in combinations_with_replacement(buttons, i):
            output = calculate_output(target, comb)
            if output == target:
                return i
        i += 1
        if i > 10:
            break
    return 0

def calculate_output(target: list[bool], comb: list[list[int]]) -> list[bool]:
    base = [False]*len(target)
    for button in comb:
        for idx in button:
            base[idx] = not base[idx]
    return base

def part1(f: TextIO) -> int:
    total = 0
    for line in f:
        target, buttons, _ = parse(line.strip())
        total += solve1(target, buttons)
    return total


def button_to_numpy(button: list[int], dim: int) -> np.ndarray:
    arr = np.zeros(dim, np.uint8)
    for idx in button:
        arr[idx] += 1
    return arr

def solve2(target: np.ndarray, buttons: list[np.ndarray]) -> int | None:
    k = len(buttons)
    A = np.stack(buttons).T
    c = np.ones(k)
    bounds = Bounds(np.zeros(k), np.inf)
    constraint = LinearConstraint(A, target, target)
    res = milp(
        c = c,
        bounds = bounds,
        constraints = constraint,
        integrality = np.ones(k),
    )
    if not res.success:
        return None
    return int(round(res.fun))


def run_thread(line: str) -> int | None:
    _, buttons, target = parse(line.strip())
    buttons = [button_to_numpy(button, len(target)) for button in buttons]
    buttons.sort(key = lambda x: x.sum(), reverse=True)
    target = np.array(target)
    return solve2(target, buttons)

def part2(f: TextIO) -> int:
    with ThreadPoolExecutor(max_workers=8) as exe:
        futs = exe.map(run_thread, f)
    return sum(futs)

