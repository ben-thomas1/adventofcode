import pytest

from io import StringIO

from adventofcode2025 import three


class TestCalculateMaxJoltage:
    @pytest.mark.parametrize(
        ("s", "expect"),
        [
            ("98765\n12345", 143),
        ]
    )
    def test__valid_inputs(self, s: str, expect: int):
        buf = StringIO(s)
        max_joltage = three.calculate_max_joltage(buf)
        assert max_joltage == expect


class TestParseBanks:
    @pytest.mark.parametrize(
        ("s", "expect"),
        [
            ("98765\n12345", [[9,8,7,6,5],[1,2,3,4,5]]),
        ]
    )
    def test__parser(self, s: str, expect: list[list[int]]):
        buf = StringIO(s)
        banks = list(three.parse_banks(buf))
        assert banks == expect


class TestMaxJoltageFromBank:
    @pytest.mark.parametrize(
        ("bank", "expect"),
        [
            ([2,5,4,9,1], 91),
            ([1,2,3,4], 34),
            ([9,8,7,6], 98),
            ([5], 5),
            ([], 0),
        ]
    )
    def test__max_joltage(self, bank: list[int], expect: int):
        max_joltage = three.max_joltage_from_bank(bank)
        assert max_joltage == expect


class TestMaxJoltageFromBankPt2:
    @pytest.mark.parametrize(
        ("bank", "n_batteries", "expect"),
        [
            ([2,5,4,9,1], 2, 91),
            ([1,2,3,4], 2, 34),
            ([9,8,7,6], 2, 98),
            ([5], 2, 5),
            ([], 2, 0),

            ([2,3,4,8,7,2,1,1,2], 3, 872),
            
            ([9,8,7,6,5,4,3,2,1,1,1,1,1,1,1], 12, 987654321111),
            ([8,1,1,1,1,1,1,1,1,1,1,1,1,1,9], 12, 811111111119),
            ([2,3,4,2,3,4,2,3,4,2,3,4,2,7,8], 12, 434234234278),
            ([8,1,8,1,8,1,9,1,1,1,1,2,1,1,1], 12, 888911112111),
        ]
    )
    def test__max_joltage(self, bank: list[int], n_batteries: int, expect: int):
        max_joltage = three.max_joltage_from_bank_v2(bank, n_batteries)
        assert max_joltage == expect


class TestIntListToInt:
    @pytest.mark.parametrize(
        ("lst", "expect"),
        [
            ([1,2,3], 123),
            (list(range(1, 10)), 123456789),
            ([4,5,2,8,7], 45287),
        ]
    )
    def test__func(self, lst: list[int], expect: int):
        val = three.int_list_to_int(lst)
        assert val == expect


EXAMPLE_TEXT = """\
987654321111111
811111111111119
234234234234278
818181911112111
"""

def test__run():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 357
    out = three.calculate_max_joltage(buf)
    assert out == expect

def test__run_pt2():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 3_121_910_778_619
    out = three.calculate_max_joltage_v2(buf, 12)
    assert out == expect


