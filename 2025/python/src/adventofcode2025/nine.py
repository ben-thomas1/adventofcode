import re
from collections import deque
from typing import TextIO, Any, Generator, Self

from pydantic import BaseModel, model_validator
from loguru import logger
from tqdm import tqdm

class Vec2(BaseModel):
    x: int
    y: int

    def __repr__(self) -> str:
        return f"({self.x}, {self.y})"

    @classmethod
    def stub(cls):
        return cls(x=0, y=0)

    @classmethod
    def new(cls, y: int, x: int) -> Self:
        return cls(x=x, y=y)

    @model_validator(mode="before")
    @classmethod
    def parse(cls, data: Any) -> Any:
        if isinstance(data, str):
            pattern = re.compile(r"^(?P<x>[0-9]+),(?P<y>[0-9]+)$")
            m = pattern.match(data)
            if not m:
                raise ValueError(f"Invalid action format: {data!r}")
            return {
                "x": int(m.group("x")),
                "y": int(m.group("y")),
            }
        return data

class Grid:
    def __init__(self, arr: int, dim: Vec2) -> None:
        self.arr: int = arr
        self.x: int = dim.x
        self.y: int = dim.y

    def __str__(self) -> str:
        return f"{bin(self.arr)} ({self.y} x {self.x})"

    def __repr__(self) -> str:
        return f"Grid({bin(self.arr)}, ({self.y} x {self.x}))"

    def __eq__(self, other: Any) -> bool:
        if not isinstance(other, Grid):
            return False
        return self.arr == other.arr and self.x == other.x and self.y == other.y

    @classmethod
    def new(cls, dim: Vec2) -> Self:
        return cls(0, dim)

    def _check_bounds(self, y: int, x: int) -> None:
        if not (0 <= x < self.x and 0 <= y < self.y):
            raise IndexError("grid index out of range")

    def _bit_index(self, y: int, x: int) -> int:
        return self.x * y + x

    def __getitem__(self, idx: tuple[int, int]) -> int:
        y, x = idx
        self._check_bounds(y, x)
        bit = self._bit_index(y, x)
        return (self.arr >> bit) & 1

    def __setitem__(self, idx: tuple[int, int], val: int) -> None:
        y, x = idx
        self._check_bounds(y, x)

        bit = self._bit_index(y, x)
        mask = 1 << bit

        if val:
            self.arr |= mask
        else:
            self.arr &= ~mask #BUG(Ben):  bits above mask are also flipped?

    def render(self) -> None:
        mapping = ['.', '#']
        logger.trace('='*self.x)
        for i in range(self.y):
            logger.trace(f"{''.join(map(lambda x: mapping[x], (self[i, j] for j in range(self.x))))}")
        logger.trace('='*self.x)
        

def calc_area(a: Vec2, b: Vec2) -> int:
    return abs(b.x - a.x + 1) * abs(b.y - a.y + 1)

def parse(f: TextIO) -> list[Vec2]:
    points = []
    for line in f:
        point = Vec2.model_validate(line.strip())
        points.append(point)
    return points

def yield_pairs(points: list[Vec2]) -> Generator[tuple[Vec2, Vec2]]:
    logger.info(f"Yielding pairs from {len(points)=} ({(len(points)-1)**2} pairs)")
    for i in range(len(points)-1):
        for j in range(1, len(points)):
            # logger.debug(f"{i=} {j=}")
            yield points[i], points[j]

def part1(f: TextIO) -> int:
    points = parse(f)
    pair = max(yield_pairs(points), key = lambda a: calc_area(*a))
    return calc_area(*pair)

def parse_with_dims(f: TextIO) -> tuple[list[Vec2], Vec2]:
    points = []
    dim = Vec2.stub()
    for line in f:
        point = Vec2.model_validate(line.strip())
        dim.x = max(dim.x, point.x)
        dim.y = max(dim.y, point.y)
        points.append(point)
    dim.x += 2
    dim.y += 2
    return points, dim

def empty_grid(dim: Vec2) -> Grid:
    # grid = [[False]*dim.x for _ in trange(dim.y)]
    grid = Grid.new(dim)
    logger.info(f"Created grid of dim: ({grid.y=} x {grid.x=})")
    return grid

def build_line_vert(grid: Grid, src: Vec2, dst: Vec2) -> None:
    f = min(src.y, dst.y)
    t = f + abs(src.y - dst.y) + 1
    logger.debug(f"Modifying: {f=} -> {t=} (@ x={src.x})")
    for i in range(f, t):
        grid[i, src.x] = True
    # grid.render()

def build_line_horiz(grid: Grid, src: Vec2, dst: Vec2) -> None:
    f = min(src.x, dst.x)
    t = f + abs(src.x - dst.x) + 1
    logger.debug(f"Modifying: {f=} -> {t=} (@ y={src.y})")
    for j in range(f, t):
        grid[src.y, j] = True
    # grid.render()

def validate_shape(grid: Grid, pair: tuple[Vec2, Vec2]) -> bool:
    p1, p2 = pair
    fy = min(p1.y, p2.y)
    ty = fy + abs(p1.y - p2.y) + 1
    fx = min(p1.x, p2.x)
    tx = fx + abs(p1.x - p2.x) + 1
    for i in range(fy, ty):
        for j in range(fx, tx):
            if not grid[i, j]:
                return False
    return True

# TODO(Ben): Change this to tuples
def flood_fill(grid: Grid, start: Vec2) -> None:
    dim = Vec2(x=grid.x, y=grid.y)
    q = deque([start])
    while q:
        logger.trace(q)
        p = q.popleft()
        grid[p.y, p.x] = True
        if 0 <= p.x-1 and not grid[p.y, p.x-1]:
            q.append(Vec2(x=p.x-1, y=p.y))
        if p.x+1 < dim.x and not grid[p.y, p.x+1]:
            q.append(Vec2(x=p.x+1, y=p.y))
        if 0 <= p.y-1 and not grid[p.y-1, p.x]:
            q.append(Vec2(x=p.x, y=p.y-1))
        if p.y+1 < dim.y and not grid[p.y+1, p.x]:
            q.append(Vec2(x=p.x, y=p.y+1))
    # grid.render()


def outline_grid(grid: Grid, points: list[Vec2]) -> None:
    logger.info("Tracing outline")
    vert = points[0].x == points[1].x
    if not vert:
        assert points[0].y == points[1].y
    last = points[0]
    for i in range(len(points)):
        point = points[(i+1) % len(points)]
        if vert:
            build_line_vert(grid, last, point)
        else:
            build_line_horiz(grid, last, point)
        vert = not vert
        last = point
    # grid.render()

def fill_grid(grid: Grid) -> None:
    logger.info("Flood fill grid")
    flood_fill(grid, Vec2(y=grid.y//2, x=grid.x//2))
    # grid.render()

def parse_grid(f: TextIO) -> tuple[Grid, list[Vec2]]:
    points, dim = parse_with_dims(f)
    logger.info(f"Parsed {len(points)=} in grid of size: {dim.y=} x {dim.x=}")
    grid = empty_grid(dim)
    outline_grid(grid, points)
    fill_grid(grid)
    return grid, points

def part2_original(f: TextIO) -> int:
    grid, points = parse_grid(f)
    max_area = 0
    n = len(points)
    for pair in tqdm(yield_pairs(points), total=n*(n-1)//2):
        area = calc_area(*pair)
        if area <= max_area:
            continue
        if validate_shape(grid, pair):
            logger.trace(pair)
            max_area = area
    return max_area





from typing import List, Tuple, TextIO
from loguru import logger


# -----------------------------------------------------------------------------
# Geometry helpers
# -----------------------------------------------------------------------------

def build_vertical_edges(points: List[Tuple[int, int]]) -> List[Tuple[int, int, int]]:
    """
    Build vertical edges from ordered polygon vertices.
    Each edge is (x, y_lo, y_hi) with y_lo < y_hi.
    """
    verticals: List[Tuple[int, int, int]] = []
    n = len(points)

    for i in range(n):
        x1, y1 = points[i]
        x2, y2 = points[(i + 1) % n]

        if x1 == x2:
            lo = min(y1, y2)
            hi = max(y1, y2)
            if lo != hi:
                verticals.append((x1, lo, hi))

    logger.debug(f"Built {len(verticals)} vertical edges")
    logger.trace(f"Vertical edges: {verticals}")
    return verticals


def build_slabs(verticals: List[Tuple[int, int, int]]) -> List[int]:
    """
    Slab boundaries are all y endpoints of vertical edges.
    """
    ys = set()
    for _, lo, hi in verticals:
        ys.add(lo)
        ys.add(hi)

    slabs = sorted(ys)
    logger.debug(f"Built {len(slabs)} vertical slabs")
    logger.trace(f"Slabs: {slabs}")
    return slabs


def compute_slab_intervals(
    verticals: List[Tuple[int, int, int]],
    slabs: List[int],
) -> List[List[Tuple[int, int]]]:
    """
    For each slab [slabs[i], slabs[i+1]), compute inclusive integer X intervals
    where interior exists, INCLUDING the polygon boundary.
    Sampling is done at midpoint y = (slabs[i] + slabs[i+1]) / 2
    to avoid vertex ambiguity.
    """
    slab_intervals: List[List[Tuple[int, int]]] = []

    for i in range(len(slabs) - 1):
        y_mid = (slabs[i] + slabs[i + 1]) / 2.0
        xs: List[int] = []

        for x, lo, hi in verticals:
            if lo <= y_mid < hi:
                xs.append(x)

        xs.sort()

        if len(xs) % 2 != 0:
            logger.warning(f"Odd crossing count at slab {i} y={y_mid}, xs={xs}")

        intervals: List[Tuple[int, int]] = []
        for j in range(0, len(xs) - 1, 2):
            a = xs[j]
            b = xs[j + 1]

            # FIX: Include boundary - continuous [a,b) -> integer columns [a, b] (not [a, b-1])
            # This includes tiles on the vertical edges at x=a and x=b
            left, right = a, b  # Changed from: right = b - 1
            if left <= right:
                intervals.append((left, right))

        slab_intervals.append(intervals)
        logger.trace(f"Slab {i} mid-y={y_mid} -> intervals={intervals}")

    logger.debug("Finished computing slab intervals")
    return slab_intervals


def rectangle_inside(
    xmin: int,
    xmax: int,
    ymin: int,
    ymax: int,
    slabs: List[int],
    slab_intervals: List[List[Tuple[int, int]]],
) -> bool:
    """
    Check if rectangle [xmin..xmax] x [ymin..ymax] is fully interior or on boundary.
    """
    for i in range(len(slabs) - 1):
        slab_lo = slabs[i]
        slab_hi = slabs[i + 1] - 1

        if slab_hi < ymin:
            continue
        if slab_lo > ymax:
            break

        intervals = slab_intervals[i]
        logger.trace(
            f"Checking slab {i} rows {slab_lo}..{slab_hi} "
            f"against cols {xmin}..{xmax}, intervals={intervals}"
        )

        ok = False
        for left, right in intervals:
            if xmin >= left and xmax <= right:
                ok = True
                break

        if not ok:
            logger.trace(
                f"Rectangle [{xmin},{xmax}]x[{ymin},{ymax}] "
                f"fails containment in slab {i}"
            )
            return False

    return True


# -----------------------------------------------------------------------------
# Entrypoint
# -----------------------------------------------------------------------------

def gpt_solve(points: List[Tuple[int, int]]) -> int:
    """
    Entry point — returns largest inclusive-tile rectangle area.
    """
    logger.info(f"Starting solve with {len(points)} points")

    if not points:
        return 0

    verticals = build_vertical_edges(points)
    if not verticals:
        logger.warning("No vertical edges found")
        return 0

    slabs = build_slabs(verticals)
    if len(slabs) < 2:
        logger.warning("Not enough slabs")
        return 0

    slab_intervals = compute_slab_intervals(verticals, slabs)

    points_sorted = sorted(points)
    R = len(points_sorted)
    max_area = 0

    tested = 0
    accepted = 0

    for i in range(R):
        x1, y1 = points_sorted[i]
        for j in range(i + 1, R):
            x2, y2 = points_sorted[j]

            dx = abs(x2 - x1)
            dy = abs(y2 - y1)
            if dx == 0 or dy == 0:
                continue

            area = (dx + 1) * (dy + 1)

            if area <= max_area:
                continue

            tested += 1

            if rectangle_inside(
                min(x1, x2),
                max(x1, x2),
                min(y1, y2),
                max(y1, y2),
                slabs,
                slab_intervals,
            ):
                max_area = area
                accepted += 1
                logger.info(
                    f"New best area={max_area} from "
                    f"({x1},{y1}) to ({x2},{y2})"
                )

    logger.info(
        f"Search complete: tested={tested}, "
        f"accepted={accepted}, max_area={max_area}"
    )

    return max_area


# -----------------------------------------------------------------------------
# Provided wrappers (for completeness)
# -----------------------------------------------------------------------------

def parse_points(f: TextIO) -> list[tuple[int, int]]:
    points = []
    for line in f:
        p = tuple(map(int, line.strip().split(",")))
        points.append(p)
    return points


def part2(f: TextIO) -> int:
    points = parse_points(f)
    return gpt_solve(points)