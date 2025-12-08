import pytest

from io import StringIO

from adventofcode2025.eight import *

class TestVec3:
    @pytest.mark.parametrize(
        ("inpt", "expect"),
        [
            ("10,10,10", Vec3(x=10, y=10, z=10)),
            ("0,-10,10", Vec3(x=0, y=-10, z=10)),
            ("10,10,10", Vec3(x=10, y=10, z=10)),
        ]
    )
    def test__parse__valid(self, inpt: str, expect: Vec3):
        point = Vec3.model_validate(inpt)
        assert point == expect

    @pytest.mark.parametrize(
        ("inpt"),
        [
            ("a,10,10"),
            ("10,10"),
            ("10,10,10,"),
            (",10,10,10"),
        ]
    )
    def test__parse__invalid(self, inpt: str):
        with pytest.raises(Exception):
            _ = Vec3.model_validate(inpt)

@pytest.mark.parametrize(
    ("a", "b", "expect"),
    [
        (Vec3(x=0,y=0,z=0), Vec3(x=10,y=10,z=10), 300),
        (Vec3(x=0,y=0,z=0), Vec3(x=10,y=-10,z=-10), 300),
        (Vec3(x=10,y=10,z=10), Vec3(x=10,y=10,z=-10), 400),
    ]
)
def test__l2_dist(a: Vec3, b: Vec3, expect: int):
    dist = l2_dist(a, b)
    assert dist == expect

def test__parse_input():
    text = "10,10,10\n0,0,0\n10,-10,0\n"
    buf = StringIO(text)
    nodes = parse_input(buf)
    expect = [
        Vec3(x=10, y=10, z=10),
        Vec3(x=0, y=0, z=0),
        Vec3(x=10, y=-10, z=0),
    ]
    assert nodes == expect

@pytest.mark.parametrize(
    ("nodes", "closest_points", "n"),
    [
        (
            [
                Vec3(x=0, y=0, z=0),
                Vec3(x=0, y=0, z=1),
                Vec3(x=0, y=0, z=2),
                Vec3(x=100, y=100, z=100),
            ],
            {(0, 1), (0, 2), (1, 2)},
            3,
        ),
        (
            [
                Vec3(x=0, y=0, z=0),
                Vec3(x=100, y=100, z=100),
                Vec3(x=0, y=0, z=1),
                Vec3(x=0, y=0, z=2),
            ],
            {(0, 2), (0, 3), (2, 3)},
            3,
        ),
    ]
)
def test__build_edgelist_heap(nodes: list[Vec3], closest_points: set[tuple[int, int]], n: int):
    el = build_limited_edgelist_heap(nodes, n)
    assert all(edge in closest_points for edge in el)

def test__build_edgelist_heap():
    inpt = [
        Vec3(x=0, y=0, z=0),
        Vec3(x=0, y=0, z=2),
        Vec3(x=100, y=100, z=100),
    ]
    expect = [
        (4, (0, 1)),
        (30_000, (0, 2)),
        (29_604, (1, 2)),
    ]
    out = build_edgelist_heap(inpt)
    assert out == expect


EXAMPLE_TEXT = """\
162,817,812
57,618,57
906,360,560
592,479,940
352,342,300
466,668,158
542,29,236
431,825,988
739,650,466
52,470,668
216,146,977
819,987,18
117,168,530
805,96,715
346,949,466
970,615,88
941,993,340
862,61,35
984,92,344
425,690,689
"""

def test__run():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 40
    out = run(buf, 10)
    assert out == expect

def test__run_pt2():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 25_272
    out = run_pt2(buf)
    assert out == expect
