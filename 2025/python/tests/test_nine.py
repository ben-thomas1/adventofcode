import pytest

import math
from io import StringIO
from copy import deepcopy

from adventofcode2025.nine import (
    Vec2, Grid,
    parse, parse_grid,
    empty_grid, outline_grid, fill_grid,
    build_line_vert, build_line_horiz, validate_shape,
    part1, part2,
)


EXAMPLE_TEXT = """\
7,1
11,1
11,7
9,7
9,5
2,5
2,3
7,3
"""

EXAMPLE_VECS = [
    Vec2(x=7,  y=1), Vec2(x=11, y=1),
    Vec2(x=11, y=7), Vec2(x=9,  y=7),
    Vec2(x=9,  y=5), Vec2(x=2,  y=5),
    Vec2(x=2,  y=3), Vec2(x=7,  y=3),
]

def reverse_bits(num: int, intlen: int) -> int:
    binary = bin(num)
    reverse = binary[-1:1:-1]
    reverse = reverse + (intlen - len(reverse))*'0'
    return int(reverse,2)

def test__reverse_bits():
    assert reverse_bits(0b0010110111, 10) == 0b1110110100
    assert reverse_bits(0b0000000001, 10) == 0b1000000000
    assert reverse_bits(0b0000100000, 10) == 0b0000010000
    assert reverse_bits(0b100100, 6) == 0b001001

EXAMPLE_X = 13
EXAMPLE_Y = 9
EXAMPLE_GRID_OUTLINE = Grid(
    arr = reverse_bits(
        num = (0b0000000000000 << 8 * EXAMPLE_X) +
              (0b0000000111110 << 7 * EXAMPLE_X) +
              (0b0000000100010 << 6 * EXAMPLE_X) +
              (0b0011111100010 << 5 * EXAMPLE_X) +
              (0b0010000000010 << 4 * EXAMPLE_X) +
              (0b0011111111010 << 3 * EXAMPLE_X) +
              (0b0000000001010 << 2 * EXAMPLE_X) +
              (0b0000000001110 << 1 * EXAMPLE_X) +
              (0b0000000000000 << 0 * EXAMPLE_X),
              intlen = EXAMPLE_X * EXAMPLE_Y,
    ),
    dim = Vec2(x=EXAMPLE_X, y=EXAMPLE_Y),
)

EXAMPLE_GRID_FILL = Grid(
    arr = reverse_bits(
        num = (0b0000000000000 << 8 * EXAMPLE_X) +
              (0b0000000111110 << 7 * EXAMPLE_X) +
              (0b0000000111110 << 6 * EXAMPLE_X) +
              (0b0011111111110 << 5 * EXAMPLE_X) +
              (0b0011111111110 << 4 * EXAMPLE_X) +
              (0b0011111111110 << 3 * EXAMPLE_X) +
              (0b0000000001110 << 2 * EXAMPLE_X) +
              (0b0000000001110 << 1 * EXAMPLE_X) +
              (0b0000000000000 << 0 * EXAMPLE_X),
              intlen = EXAMPLE_X * EXAMPLE_Y,
    ),
    dim = Vec2(x=EXAMPLE_X, y=EXAMPLE_Y),
)


class TestVec2:
    @pytest.mark.parametrize(
        ("text", "expect"),
        [
            ("1,2", Vec2(x=1, y=2)),
            ("0,2", Vec2(x=0, y=2)),
            ("0,0", Vec2(x=0, y=0)),
            ("100000,200000", Vec2(x=100_000, y=200_000)),
        ]
    )
    def test__parse__valid(self, text: str, expect: Vec2):
        vec = Vec2.model_validate(text)
        assert vec == expect

@pytest.mark.parametrize(
    ("text", "expect"),
    [
        ("0,0\n2,9\n10,100\n", [Vec2(x=0, y=0), Vec2(x=2, y=9),Vec2(x=10, y=100),]),
        (EXAMPLE_TEXT, EXAMPLE_VECS),
    ]
)
def test__parse(text: str, expect: list[Vec2]):
    buf = StringIO(text)
    assert parse(buf) == expect

def test__part1():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 50
    assert part1(buf) == expect


@pytest.mark.parametrize(
    ("dim"),
    [
        (Vec2(x=1, y=1)),
        (Vec2(x=3, y=3)),
        (Vec2(x=10, y=10)),
        (Vec2(x=1_000, y=1_000)),
    ]
)
def test__empty_grid(dim: Vec2):
    grid = empty_grid(dim)
    assert grid.y == dim.y
    assert grid.x == dim.x
    assert grid.arr == 0
    #NOTE(Ben): This should be moved to a different test
    assert int(math.ceil(math.log10(grid.arr + 1))) <= grid.x * grid.y


@pytest.mark.parametrize(
    ("points", "expect"),
    [
        (
            (Vec2(x=0, y=0), Vec2(x=2, y=0)),
            Grid(reverse_bits(0b111000000, 9), Vec2.new(3, 3)),
        ),
        (
            (Vec2(x=0, y=1), Vec2(x=2, y=1)),
            Grid(reverse_bits(0b000111000, 9), Vec2.new(3, 3)),
        ),
        (
            (Vec2(x=0, y=2), Vec2(x=2, y=2)),
            Grid(reverse_bits(0b000000111, 9), Vec2.new(3, 3)),
        ),
    ]
)
def test__build_line_horiz(points: tuple[Vec2, Vec2], expect: Grid):
    dim = Vec2(y=expect.y, x=expect.x)
    grid = empty_grid(dim)
    p1, p2 = points
    build_line_horiz(grid, p1, p2)
    assert grid == expect

@pytest.mark.parametrize(
    ("points", "expect"),
    [
        (
            (Vec2(x=0, y=0), Vec2(x=0, y=2)),
            Grid(reverse_bits(0b100100100, 9), Vec2.new(3, 3)),
        ),
        (
            (Vec2(x=1, y=0), Vec2(x=1, y=2)),
            Grid(reverse_bits(0b010010010, 9), Vec2.new(3, 3)),
        ),
        (
            (Vec2(x=2, y=0), Vec2(x=2, y=2)),
            Grid(reverse_bits(0b001001001, 9), Vec2.new(3, 3)),
        ),
    ]
)
def test__build_line_vert(points: tuple[Vec2, Vec2], expect: Grid):
    dim = Vec2(y=expect.y, x=expect.x)
    grid = empty_grid(dim)
    p1, p2 = points
    build_line_vert(grid, p1, p2)
    assert grid == expect

@pytest.mark.parametrize(
    ("points", "expect"),
    [
        (
            EXAMPLE_VECS,
            EXAMPLE_GRID_OUTLINE,
        ),
    ]
)
def test__outline_grid(points: list[Vec2], expect: Grid):
    dim = Vec2(y=expect.y, x=expect.x)
    grid = empty_grid(dim)
    outline_grid(grid, points)
    assert grid == expect

@pytest.mark.parametrize(
    ("text", "expect_grid", "expect_vecs"),
    [
        (EXAMPLE_TEXT, EXAMPLE_GRID_FILL, EXAMPLE_VECS),
    ]
)
def test__parse_grid(text: str, expect_grid: Grid, expect_vecs: list[Vec2]):
    buf = StringIO(text)
    grid, points = parse_grid(buf)
    assert points == expect_vecs
    assert grid == expect_grid

def test__part2():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 24
    assert part2(buf) == expect

