import pytest

from io import StringIO
from typing import TextIO

from loguru import logger

from adventofcode2025 import five


class TestIntervalSet:
    VALID_INTERVALS = [
        five.Interval(left=0, right=4),
        five.Interval(left=8, right=12),
        five.Interval(left=15, right=16),
        five.Interval(left=19, right=21),
        five.Interval(left=30, right=35),
    ]
    def test__binary_search_low(self):
        iset = five.IntervalSet(self.VALID_INTERVALS)
        assert iset.check_membership(2)
        assert iset.check_membership(0)
        assert iset.check_membership(4)
    
        assert iset.check_membership(9)
        assert iset.check_membership(8)
        assert iset.check_membership(12)

        assert iset.check_membership(32)
        assert iset.check_membership(30)
        assert iset.check_membership(35)

        assert not iset.check_membership(5)
        assert not iset.check_membership(18)
        assert not iset.check_membership(27)


    def test__binary_search_low__many_ranges(seld):
        end = 1_000
        iset = five.IntervalSet(
            [five.Interval(left=i+1, right=i+9) for i in range(0, end, 10)]
        )
        for i in range(end):
            if i % 10 == 0:
                assert not iset.check_membership(i)
            else:
                assert iset.check_membership(i)


    def test__binary_search_low__many_ranges_overlapping(self):
        def generator():
            for i in range(0, end, 10):
                for j in range(1, 4):
                    yield five.Interval(left=i+j, right=i+j+6)
        end = 1_000
        iset = five.IntervalSet.from_generator(generator())
        for i in range(end):
            if i % 10 == 0:
                assert not iset.check_membership(i)
            else:
                assert iset.check_membership(i)


    @pytest.mark.parametrize(
        ("intervals", "expect"),
        [
            ([
                five.Interval(left=0, right=4),
                five.Interval(left=6, right=9),
            ], [
                five.Interval(left=0, right=4),
                five.Interval(left=6, right=9),
            ]),
            ([
                five.Interval(left=0, right=4),
                five.Interval(left=2, right=5),
            ], [
                five.Interval(left=0, right=5),
            ]),
            ([
                five.Interval(left=0, right=4),
                five.Interval(left=2, right=3),
            ], [
                five.Interval(left=0, right=4),
            ]),
        ]
    )
    def test__combine_intervals(self, intervals, expect):
        five.IntervalSet.combine_intervals(intervals)
        assert intervals == expect


def test__yield_intervals():
    buf = StringIO("""\
0-9
13-31
100-121
101-200

0
3
6
8""")
    expect = [
        five.Interval(left=0, right=9),
        five.Interval(left=13, right=31),
        five.Interval(left=100, right=121),
        five.Interval(left=101, right=200),
    ]
    assert list(five.yield_intervals(buf)) == expect


def test__yield_ingradients():
    buf = StringIO("0\n3\n6\n8")
    expect = [0, 3, 6, 8]
    assert list(five.yield_ingredients(buf)) == expect


def test__parse_input():
    buf = StringIO("""\
0-9
13-31
100-121
101-200

0
3
6
8""")
    expect1 = [
        five.Interval(left=0, right=9),
        five.Interval(left=13, right=31),
        five.Interval(left=100, right=121),
        five.Interval(left=101, right=200),
    ]
    expect2 = [0, 3, 6, 8]
    assert list(five.yield_intervals(buf)) == expect1
    assert list(five.yield_ingredients(buf)) == expect2


@pytest.mark.parametrize(
    ("text", "expect"),
    [
        ("0-3\n6-9\n\n0\n4\n5\n8", 2)
    ]
)
def test__count_fresh_ingredients(text, expect):
    buf = StringIO(text)
    assert five.count_fresh_ingredients(buf) == expect

@pytest.mark.parametrize(
    ("text", "expect"),
    [
        ("0-3\n6-9\n\n0\n4\n5\n8", 8)
    ]
)
def test__count_all_possible_fresh(text, expect):
    buf = StringIO(text)
    assert five.count_all_possible_fresh(buf) == expect


EXAMPLE_TEXT = """\
3-5
10-14
16-20
12-18

1
5
8
11
17
32 
"""

def test__run():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 3
    out = five.count_fresh_ingredients(buf)
    assert out == expect

def test__run_pt2():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 14
    out = five.count_all_possible_fresh(buf)
    assert out == expect

