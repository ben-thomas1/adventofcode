#!/usr/bin/env python

import sys
from pathlib import Path
from typing import Tuple, List


def parse_args() -> Path:
    if len(sys.argv) != 2:
        print("Usage: 1.py [PATH]")
    
    return Path(sys.argv[1])

def parse_input(path: Path) -> Tuple[List[int], List[int]]:
    lst1 = []
    lst2 = []
    with path.open('r') as f:
        for row in f:
            a, b = row.strip().split()
            lst1.append(int(a))
            lst2.append(int(b))
    
    return lst1, lst2


def main():
    path = parse_args()
    l1, l2 = parse_input(path)
    l1.sort()
    l2.sort()
    
    s = 0
    for a, b in zip(l1, l2):
        s += abs(a - b)
    
    print(s)


if __name__ == "__main__":
    main()
