import re
from typing import TextIO, Self, Any, Generator

from pydantic import BaseModel, Field, model_validator
from loguru import logger


class Interval(BaseModel):
    left: int = Field(ge=0)
    right: int = Field(ge=1)

    def __len__(self) -> int:
        return self.right - self.left + 1

    def __str__(self) -> str:
        return f"{self.left}->{self.right}"

    @model_validator(mode="after")
    def validate(self) -> Self:
        if self.left > self.right:
            raise ValueError(f"Interval.left ({self.left}) must be less than Interval.right ({self.right})")
        return self

    @model_validator(mode="before")
    @classmethod
    def parse(cls, data: Any):
        if not isinstance(data, str):
            return data
        pattern = re.compile(r"^(?P<left>[0-9]+)-(?P<right>[0-9]+)$")
        m = pattern.match(data)
        if not m:
            raise ValueError(f"Invalid input: {data!r}")
        return {
            "left": m.group("left"),
            "right": m.group("right"),
        }


class IntervalSet:
    def __init__(self, iset: list[Interval]) -> None:
        self.set = iset

    def __getitem__(self, idx: int) -> Interval:
        return self.set[idx]

    def __len__(self) -> int:
        return len(self.set)

    def __str__(self) -> str:
        return ','.join(map(str, self))

    def __iter__(self) -> Generator[Interval]:
        for interval in self.set:
            yield interval

    @classmethod
    def from_generator(cls, gen: Generator[Interval]) -> Self:
        interval_array = list(gen)
        interval_array.sort(key = lambda x: x.left)
        cls.combine_intervals(interval_array)
        return cls(interval_array)
    
    def check_membership(self, val: int) -> bool:
        logger.debug(f"Checking for {val}")
        if len(self) == 0:
            raise ValueError("Cant search empty array")
        elif len(self) == 1:
            interval = self[0]
            return interval.left <= val <= interval.right

        i = 0
        j = len(self) - 1
        while i <= j:
            mid = (i + j) // 2
            logger.debug(f"{i}, {j}, {mid}")
            if val < self[mid].left:
                if i == j:
                    return False
                j = mid
            elif val > self[mid].right:
                i = mid + 1
            else:
                return True
        return False

    @staticmethod
    def combine_intervals(arr: list[Interval]) -> None:
        # NOTE(Ben): Arr MUST be sorted by Interval.left
        if len(arr) < 2:
            return
        curr = 0
        runner = 1
        while runner < len(arr):
            if arr[runner].left <= arr[curr].right + 1:
                arr[curr].right = max(arr[curr].right, arr[runner].right)
                runner += 1
            else:
                curr += 1
                arr[curr] = arr[runner]
                arr[curr].left = arr[runner].left
                arr[curr].right = arr[runner].right
        del arr[curr+1:]


def yield_intervals(f: TextIO) -> Generator[Interval]:
    while (line := f.readline()) != '\n':
        yield Interval.model_validate(line.strip())

def yield_ingredients(f: TextIO) -> Generator[int]:
    for line in f:
        yield int(line.strip())


def part1(f: TextIO) -> int:
    count = 0
    iset = IntervalSet.from_generator(yield_intervals(f))
    logger.debug(iset)
    for ingredient in yield_ingredients(f):
        logger.debug(f"Checking: {ingredient}")
        if iset.check_membership(ingredient):
            logger.debug(f"Found fresh ingredient: {ingredient}")
            count += 1
    return count


def part2(f: TextIO) -> int:
    count = 0
    iset = IntervalSet.from_generator(yield_intervals(f))
    for interval in iset:
        count += len(interval)
    return count

