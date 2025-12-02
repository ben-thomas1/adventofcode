import re
from enum import Enum
from typing import Iterable, Any, Tuple, TextIO

from pydantic import BaseModel, Field, model_validator

from loguru import logger


class Direction(Enum):
    LEFT = "L"
    RIGHT = "R"


class Action(BaseModel):
    dir: Direction
    val: int = Field(ge=0, lt=1000)

    @model_validator(mode="before")
    @classmethod
    def parse_compact(cls, data: Any):
        if isinstance(data, str):
            pattern = re.compile(r"^(?P<dir>[LR])(?P<val>\d+)$")
            m = pattern.match(data)
            if not m:
                raise ValueError(f"Invalid action format: {data!r}")
            return {
                "dir": Direction(m.group("dir")),
                "val": int(m.group("val")),
            }
        return data


class Dial(BaseModel):
    pos: int = Field(ge=0, lt=100)
    landed_on_zero: int = Field(default=0)
    touched_zero: int = Field(default=0)

    def update(self, act: Action) -> None:
        match act.dir:
            case Direction.RIGHT:
                crosses, self.pos = divmod(self.pos + act.val, 100)
            case Direction.LEFT:
                if self.pos == 0:
                    crosses = act.val // 100
                else:
                    if act.val < self.pos:
                        crosses = 0
                    else:
                        crosses = 1 + (act.val - self.pos) // 100
                self.pos = (self.pos - act.val) % 100

        if self.pos == 0:
            self.landed_on_zero += 1

        self.touched_zero += crosses


def count_zeros(inputs: Iterable[str]) -> Tuple[int, int]:
    dial = Dial(pos=50)
    for line in inputs:
        line = line.strip()
        if not line:
            continue
        action = Action.model_validate(line)
        logger.debug(f"{dial.pos:2d} {action.dir.value} {action.val:3d} -> ", end="")
        dial.update(action)
        logger.debug(f"{dial.pos:2d} {dial.landed_on_zero:4d} {dial.touched_zero:4d}")
    return dial.landed_on_zero, dial.touched_zero


def part1(f: TextIO) -> int:
    pt1, _ = count_zeros(map(lambda x: x.strip(), f))
    return pt1

def part2(f: TextIO) -> int:
    _, pt2 = count_zeros(map(lambda x: x.strip(), f))
    return pt2

