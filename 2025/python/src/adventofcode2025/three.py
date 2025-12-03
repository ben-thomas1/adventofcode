from typing import TextIO, Generator

from loguru import logger


def parse_banks(f: TextIO) -> Generator[list[int]]:
    for line in f:
        bank = list(map(int, line.strip()))
        logger.debug(f"Parsing bank: {line.strip()} -> {bank}")
        yield bank


def max_joltage_from_bank(bank: list[int]) -> int:
    if len(bank) == 0:
        return 0
    elif len(bank) == 1:
        return bank[0]

    high = 0
    second = 0
    for i in range(len(bank)-1):
        if bank[i] > high:
            high = bank[i]
            second = 0
        elif bank[i] > second:
            second = bank[i]
    if bank[-1] > second:
        second = bank[-1]
    max_joltage = 10*high + second
    logger.debug(f"Analyzing bank: {bank} -> {max_joltage}")
    return max_joltage


def part1(f: TextIO) -> int:
    max_joltage = 0
    for bank in parse_banks(f):
        max_joltage += max_joltage_from_bank(bank)
    return max_joltage


def int_list_to_int(lst: list[int]) -> int:
    out = 0
    for i, val in enumerate(reversed(lst)):
        out += 10**i * val
    return out

def max_joltage_from_bank_v2(bank: list[int], n_batteries: int) -> int:
    if len(bank) <= n_batteries:
        return int_list_to_int(bank)
    rtn = []
    last_idx = -1
    curr_max = 0
    for rem in range(n_batteries, 0, -1):
        for i in range(last_idx + 1, len(bank) - rem + 1):
            logger.debug(f"{last_idx=}, {curr_max=} - {i=} - {bank[i]=}")
            if bank[i] > curr_max:
                curr_max = bank[i]
                last_idx = i
        rtn.append(curr_max)
        curr_max = 0
    return int_list_to_int(rtn)

def part2(f: TextIO, n_batteries: int = 12) -> int:
    max_joltage = 0
    for bank in parse_banks(f):
        max_joltage += max_joltage_from_bank_v2(bank, n_batteries)
    return max_joltage




