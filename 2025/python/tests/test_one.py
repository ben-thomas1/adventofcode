import pytest

from io import StringIO

from adventofcode2025.one import (
    Direction,
    Action, Dial,
    count_zeros,
    run, run_pt2,
)


class TestDirection:
    def test__valid_input(self):
        assert Direction("L") == Direction.LEFT
        assert Direction("R") == Direction.RIGHT

    def test__invalid_input__wrong_letter(self):
        with pytest.raises(ValueError):
            _ = Direction("A")
        with pytest.raises(ValueError):
            _ = Direction("Q")
        with pytest.raises(ValueError):
            _ = Direction("a")
        with pytest.raises(ValueError):
            _ = Direction("l")
        with pytest.raises(ValueError):
            _ = Direction(0)


class TestAction:
    def test__valid_input(self):
        act = Action(
            dir = Direction.LEFT,
            val = 50
        )
        assert act.dir == Direction.LEFT
        assert act.val == 50

        act = Action(
            dir = Direction.RIGHT,
            val = 12
        )
        assert act.dir == Direction.RIGHT
        assert act.val == 12

    # def test__invalid_input__invalid_dir(self):
    #     with pytest.raises(ValidationError):
    #         act = Action(
    #             dir = "L",
    #             val = 12,
    #         )

    def test__invalid_input__val_outside_range(self):
        with pytest.raises(ValueError):
            _ = Action(
                dir = Direction.LEFT,
                val = -10,
            )
        with pytest.raises(ValueError):
            _ = Action(
                dir = Direction.LEFT,
                val = 1000,
            )


class TestDial:
    def test__simple_updates(self):
        dial = Dial(pos=50)
        assert dial.pos == 50

        act = Action(dir=Direction.RIGHT, val=10)
        dial.update(act)
        assert dial.pos == 60

        act = Action(dir=Direction.LEFT, val=50)
        dial.update(act)
        assert dial.pos == 10

    def test__wrapping_updates(self):
        dial = Dial(pos=10)
        assert dial.pos == 10

        act = Action(dir=Direction.LEFT, val=20)
        dial.update(act)
        assert dial.pos == 90

        act = Action(dir=Direction.RIGHT, val=52)
        dial.update(act)
        assert dial.pos == 42


class TestCountZeros:
    def test__landed__0(self):
        actions = iter([
            "R10",
            "L21",
            "L52",
            "R9",
        ])
        count, _ = count_zeros(actions)
        assert count == 0

    def test__landed__1(self):
        actions = iter([
            "L12",
            "R62",
            "L22",
        ])
        count, _ = count_zeros(actions)
        assert count == 1

    def test__passed__0(self):
        actions = [
            "L45",
            "R76",
            "L12",
        ]
        _, count = count_zeros(actions)
        assert count == 0

    def test__passed__1_right(self):
        actions = [
            "L45",
            "R76",
            "R100",
        ]
        _, count = count_zeros(actions)
        assert count == 1

    def test__passed__1_left(self):
        actions = [
            "L45",
            "R76",
            "L121",
        ]
        _, count = count_zeros(actions)
        assert count == 1

    def test__passed__10_left(self):
        actions = [
            "L999",
        ]
        _, count = count_zeros(actions)
        assert count == 10

    def test__passed__complex(self):
        actions = [
            "L100",
            "R100",
            "L50",
            "R100",
        ]
        _, count = count_zeros(actions)
        assert count == 4


EXAMPLE_TEXT = """\
L68
L30
R48
L5
R60
L55
L1
L99
R14
L82
"""

def test__run():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 3
    out = run(buf)
    assert out == expect

def test__run_pt2():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 6
    out = run_pt2(buf)
    assert out == expect


