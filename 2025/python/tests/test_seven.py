import pytest

from io import StringIO

from adventofcode2025 import seven

@pytest.mark.parametrize(
    ("above", "row", "expect", "ecount"),
    [
        (
            list(".......S......."),
            list("..............."),
            list(".......|......."),
            0,
        ),
        (
            list("......|........"),
            list("..............."),
            list("......|........"),
            0,
        ),
        (
            list("......|........"),
            list("......^........"),
            list(".....|^|......."),
            1,
        ),
        (
            list("......|........"),
            list("......^^......."),
            list(".....|^^......."),
            1,
        ),
        (
            list("..|....|...||.."),
            list("..^....^...^..."),
            list(".|^|..|^|.|^|.."),
            3,
        ),
    ]
)
def test__step(above, row, expect, ecount):
    count = seven.step(above, row)
    assert row == expect
    assert count == ecount


def test__find_source__valid():
    line = list(".......S.......")
    source_x = seven.find_source(line)
    assert source_x == 7

def test__find_source__no_source():
    line = list("...............")
    with pytest.raises(ValueError):
        _ = seven.find_source(line)


EXAMPLE_TEXT = """\
.......S.......
...............
.......^.......
...............
......^.^......
...............
.....^.^.^.....
...............
....^.^...^....
...............
...^.^...^.^...
...............
..^...^.....^..
...............
.^.^.^.^.^...^.
...............
"""

def test__run():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 21
    out = seven.run(buf)
    assert out == expect

def test__run_pt2():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 40
    out = seven.run_pt2(buf)
    assert out == expect

