import re
from typing import Self, Any, Generator, TextIO
from functools import reduce, lru_cache

from pydantic import BaseModel, Field, model_validator
from loguru import logger


class Range(BaseModel):
    start: int = Field(ge=0)
    end: int = Field(ge=0)

    @model_validator(mode="after")
    def validate(self) -> Self:
        if self.start > self.end:
            raise ValueError("Start must be lower than end")
        return self

    @model_validator(mode="before")
    @classmethod
    def parse(self, data: Any):
        if isinstance(data, str):
            pattern = re.compile(r"^(?P<start>[0-9]+)-(?P<end>[0-9]+)$")
            m = pattern.match(data)
            if not m:
                raise ValueError(f"Invalid range format: {data!r}")
            return {
                "start": m.group("start"),
                "end": m.group("end"),
            }
        return data


# @beartype
def is_invalid(token: str, nparts: int) -> bool:
    partlen = len(token) // nparts
    for i in range(nparts-1):
        if token[i*partlen:(i+1)*partlen] != token[(i+1)*partlen:(i+2)*partlen]:
            return False
    return True



@lru_cache
def get_factors(a: int) -> list[int]:
    factors = []
    for b in range(2, a // 2 + 1):
        if a % b == 0:
            factors.append(b)
    if a != 1:
        factors.append(a)
    return factors


def sum_invalid_in_range(r: Range) -> tuple[int, int]:
    invalids = set()
    for i in range(r.start, r.end+1):
        logger.trace(f"Checking: {i}")
        s = str(i)
        factor = 2
        logger.trace(f"Checking: {i} against {factor}")
        if is_invalid(s, factor):
            logger.info(f"Found invalid: {s}")
            invalids.add(i)
            break
    logger.debug(sorted(invalids))
    count = len(invalids)
    sm = sum(invalids)
    logger.debug(f"{r.start} -> {r.end} = {sm=}({count=})")
    return count, sm

def sum_invalid_in_range_pt2(r: Range) -> tuple[int, int]:
    invalids = set()
    for i in range(r.start, r.end+1):
        logger.trace(f"Checking: {i}")
        s = str(i)
        factors = get_factors(len(s))
        for factor in factors:
            logger.trace(f"Checking: {i} against {factor}")
            if is_invalid(s, factor):
                logger.info(f"Found invalid: {s}")
                invalids.add(i)
                break
    logger.debug(sorted(invalids))
    count = len(invalids)
    sm = sum(invalids)
    logger.debug(f"{r.start} -> {r.end} = {sm=}({count=})")
    return count, sm


def parse_input(f: TextIO) -> Generator[Range]:
    text = f.read()
    logger.debug(text)
    for s in text.split(','):
        r = Range.model_validate(s)
        logger.debug(r)
        yield r


def part1(f: TextIO) -> int:
    _, out = reduce(
        lambda x, y: (x[0] + y[0], x[1] + y[1]),
        map(sum_invalid_in_range, parse_input(f)),
        (0, 0),
    )
    return out

def part2(f: TextIO) -> int:
    _, out = reduce(
        lambda x, y: (x[0] + y[0], x[1] + y[1]),
        map(sum_invalid_in_range_pt2, parse_input(f)),
        (0, 0),
    )
    return out

