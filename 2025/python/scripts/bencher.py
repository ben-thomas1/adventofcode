import sys
import time


from adventofcode2025 import eight


def main() -> None:
    if len(sys.argv) == 1:
        f = sys.stdin
    else:
        f = open(sys.argv[1], 'r')
    t0 = time.perf_counter()
    # result = eight.part1(f)
    result = eight.part2(f)
    t1 = time.perf_counter()
    f.close()
    print(f" 1-1 - {t1-t0:.3f}s: {result:_}")

if __name__ == "__main__":
    main()

