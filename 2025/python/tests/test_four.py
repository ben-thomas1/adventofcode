import pytest

from io import StringIO

from adventofcode2025 import four


class TestParseInput:
    def test__small(self):
        inpt = StringIO("""\
.@@.
@.@.
...@""")
        expect = [
            [0, 1, 1, 0],
            [1, 0, 1, 0],
            [0, 0, 0, 1],
        ]
        grid = four.parse_input(inpt)
        assert grid == expect


class TestCountSurrounding:
    def test__middle(self):
        grid = [
            [0, 1, 1, 0],
            [1, 0, 1, 1],
            [0, 0, 0, 1],
        ]
        i, j = 1, 2
        expect = 4
        count = four.count_surrounding(grid, j, i)
        assert count == expect

    def test__edge(self):
        grid = [
            [0, 1, 1, 0],
            [1, 0, 1, 1],
            [0, 0, 0, 1],
        ]
        i, j = 1, 3
        expect = 3
        count = four.count_surrounding(grid, j, i)
        assert count == expect


class TestCountMovable:
    def test__small(self):
        grid = [
            [0, 1, 1, 0],
            [1, 0, 1, 1],
            [0, 0, 0, 1],
        ]
        expect = 5
        count = four.iter_movable(grid)
        assert count == expect


EXAMPLE_TEXT = """\
..@@.@@@@.
@@@.@.@.@@
@@@@@.@.@@
@.@@@@..@.
@@.@@@@.@@
.@@@@@@@.@
.@.@.@.@@@
@.@@@.@@@@
.@@@@@@@@.
@.@.@@@.@.
"""

def test__run():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 13
    grid = four.parse_input(buf)
    out = four.iter_movable(grid)
    assert out == expect

def test__run_pt2():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 43
    grid = four.parse_input(buf)
    out = four.remove_movable(grid)
    assert out == expect

