#!/usr/bin/env python

import sys
import math
from functools import lru_cache
from typing import Tuple, List


def main():
    path: str    = sys.argv[1]
    nticks: int  = int(sys.argv[2])
    
    vals = parse_input(path, nticks)
    
    s: int = 0
    for val, nticks in vals:
        s += run(val, nticks)
    
    print(s)


def parse_input(path: str, nticks: int) -> List[Tuple[int, int]]:
    vals = []
    with open(path, 'r') as f:
        for stone in map(int, f.read().strip().split()):
            vals.append((stone, nticks))
    return vals

@lru_cache(maxsize=1<<20)
def run(val: int, nticks: int) -> None:
    if nticks == 0:
        return 1

    val, other = apply_rules(val)
    s = run(val, nticks-1)
    if other is not None:
        s += run(other, nticks-1)
    return s

def apply_rules(val:int) -> Tuple[int, int|None]:
    if val == 0:
        return 1, None
    elif (ilen := math.floor(math.log10(val) + 1)) % 2 == 0:
        mod = 10**(ilen//2)
        return val // mod, val % mod
    else:
        return val * 2024, None


if __name__ == "__main__":
    main()

