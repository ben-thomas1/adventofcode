import pytest

from io import StringIO

from adventofcode2025 import six


def test_parse_input__valid():
    text = "10 20\n 2  6\n+  *  "
    buf = StringIO(text)
    expect = [
        six.Problem(op=six.Op.ADD, args=[10,2]),
        six.Problem(op=six.Op.MUL, args=[20,6]),
    ]
    assert list(six.parse_input(buf)) == expect


@pytest.mark.parametrize(
    ("prob", "expect"),
    [
        (six.Problem(op=six.Op.ADD, args=[10,2]), 12),
        (six.Problem(op=six.Op.ADD, args=[10,0]), 10),
        (six.Problem(op=six.Op.ADD, args=[10,-10]), 0),
        (six.Problem(op=six.Op.ADD, args=[10,-100]), -90),
        (six.Problem(op=six.Op.ADD, args=[123_123_123_123, 111_111_111_111]), 234_234_234_234),
        
        (six.Problem(op=six.Op.MUL, args=[20,6]), 120),
        (six.Problem(op=six.Op.MUL, args=[20,1]), 20),
        (six.Problem(op=six.Op.MUL, args=[20,0]), 0),
        (six.Problem(op=six.Op.MUL, args=[20,-10]), -200),
    ]
)
def test__resolve_problem(prob: six.Problem, expect: int):
    assert six.resolve_problem(prob) == expect


def test__parse_input_pt2():
    text = "10 22\n 2  6\n+  * \n"
    buf = StringIO(text)
    expect = [
        (six.Op.ADD, 1),
        (six.Op.NUL, 2),
        None,
        (six.Op.MUL, 2),
        (six.Op.NUL, 26),
    ]
    assert list(six.parse_input_pt2(buf)) == expect


def test__pt2_to_problem():
    inpt = [
        (six.Op.ADD, 1),
        (six.Op.NUL, 2),
        None,
        (six.Op.MUL, 2),
        (six.Op.NUL, 26),
    ]
    expect = [
        six.Problem(op=six.Op.ADD, args=[1,2]),
        six.Problem(op=six.Op.MUL, args=[2, 26]),
    ]
    problems = list(six.pt2_to_problem(iter(inpt)))
    assert problems == expect


EXAMPLE_TEXT = """\
123 328  51 64 
 45 64  387 23 
  6 98  215 314
*   +   *   +  
"""

def test__run():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 4_277_556
    out = six.run(buf)
    assert out == expect

def test__run_pt2():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 3_263_827
    out = six.run_pt2(buf)
    assert out == expect


