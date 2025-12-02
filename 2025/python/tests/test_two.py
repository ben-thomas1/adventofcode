import pytest

from io import StringIO

from adventofcode2025.two import (
    Range,
    sum_invalid_in_range, sum_invalid_in_range_pt2,
    is_invalid, get_factors,
    count_invalid, count_invalid_pt2,
)

class TestRange:
    def test__valid_inputs(self):
        r = Range(start=10, end=100)
        assert r.start == 10
        assert r.end == 100
        
        r = Range.model_validate("10-100")
        assert r.start == 10
        assert r.end == 100

    def test__valid_large_inputs(self):
        r = Range(start=1_943_616_911, end=2_716_814_547)
        assert r.start == 1_943_616_911
        assert r.end == 2_716_814_547

        r = Range.model_validate("1943616911-2716814547")
        assert r.start == 1_943_616_911
        assert r.end == 2_716_814_547

    def test__invalid_inputs__end_gt_start(self):
        with pytest.raises(ValueError):
            _ = Range(start=30, end=15)

        with pytest.raises(ValueError):
            _ = Range.model_validate("30-15")

    def test__invalid_inputs__malformed_str(self):
        with pytest.raises(ValueError):
            _ = Range.model_validate("-10")
        
        with pytest.raises(ValueError):
            _ = Range.model_validate("10-")
        
        with pytest.raises(ValueError):
            _ = Range.model_validate("23_50")
        
        with pytest.raises(ValueError):
            _ = Range.model_validate("-10-23")
        
        with pytest.raises(ValueError):
            _ = Range.model_validate("10-23,")


class TestSumInvalidInRange:
    def test__simple(self):
        count, sm = sum_invalid_in_range_pt2(Range(start=11, end=22))
        assert count == 2
        assert sm == 33

    def test__small_range_large_nums(self):
        count, sm = sum_invalid_in_range_pt2(Range(start=1_188_511_880, end=1_188_511_890))
        assert count == 1
        assert sm == 1_188_511_885

    def test__large_range(self):
        count, sm = sum_invalid_in_range_pt2(Range(start=100_000, end=200_000))
        assert count == 109
        assert sm == 16_318_484


class TestCheckInvalid:
    def test__valid_2(self):
        assert is_invalid("11", 2)
        assert is_invalid("9191", 2)
        assert is_invalid("234234", 2)
        assert is_invalid("55555555", 2)
        assert is_invalid("8273682736", 2)

    def test__invalid_2(self):
        assert not is_invalid("12", 2)
        assert not is_invalid("9291", 2)
        assert not is_invalid("230234", 2)
        assert not is_invalid("55585555", 2)
        assert not is_invalid("8273882736", 2)

    def test__valid_3(self):
        assert is_invalid("111", 3)
        assert is_invalid("121212", 3)
        assert is_invalid("123123123", 3)
        assert is_invalid("123412341234", 3)
        assert is_invalid("123451234512345", 3)

    def test__invalid_3(self):
        assert not is_invalid("121", 3)
        assert not is_invalid("122212", 3)
        assert not is_invalid("123323123", 3)
        assert not is_invalid("123492341234", 3)
        assert not is_invalid("123450234512345", 3)
        

class TestGetFactors:
    def test__no_factors(self):
        assert get_factors(3) == [3]
        assert get_factors(7) == [7]
        assert get_factors(19) == [19]

    def test__has_factors(self):
        assert get_factors(10) == [2, 5, 10]
        assert get_factors(12) == [2, 3, 4, 6, 12]


EXAMPLE_TEXT = """\
11-22,95-115,998-1012,1188511880-1188511890,222220-222224,1698522-1698528,446443-446449,38593856-38593862,565653-565659,824824821-824824827,2121212118-2121212124
"""

@pytest.mark.xfail
def test__run():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 7, 1_227_775_554
    count, sm = count_invalid(buf)
    assert count == expect[0]
    assert sm == expect[1]

def test__run_pt2():
    buf = StringIO(EXAMPLE_TEXT)
    expect = 13, 4_174_379_265
    count, sm = count_invalid_pt2(buf)
    assert count == expect[0]
    assert sm == expect[1]


