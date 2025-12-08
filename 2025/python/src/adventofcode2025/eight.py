import re
from typing import TextIO, Any
from functools import reduce
from heapq import heapify, heappop, nsmallest

import networkx as nx
from pydantic import BaseModel, model_validator
from loguru import logger


N_COMPONENTS_PT1 = 3


class Vec3(BaseModel):
    x: int
    y: int
    z: int

    def __str__(self) -> str:
        return f"({self.x:_}, {self.y:_}, {self.z:_})"

    @model_validator(mode="before")
    @classmethod
    def parse(self, data: Any):
        if isinstance(data, str):
            pattern = re.compile(r"^(?P<x>-?[0-9]+),(?P<y>-?[0-9]+),(?P<z>-?[0-9]+)$")
            m = pattern.match(data)
            if not m:
                raise ValueError(f"Invalid range format: {data!r}")
            return {
                "x": m.group("x"),
                "y": m.group("y"),
                "z": m.group("z"),
            }
        return data


def l2_dist(a: Vec3, b: Vec3) -> int:
    return (b.x - a.x)**2 + (b.y - a.y)**2 + (b.z - a.z)**2

def parse_input(f: TextIO) -> list[Vec3]:
    return [Vec3.model_validate(line.strip()) for line in f]

def build_limited_edgelist_heap(nodes: list[Vec3], size: int) -> list[tuple[int, int]]:
    el = [(i, j) for i in range(len(nodes)-1) for j in range(i+1, len(nodes))]
    return nsmallest(size, el, key = lambda edge: l2_dist(nodes[edge[0]], nodes[edge[1]]))

def find_largest_connected_components(g: nx.Graph) -> list[int]:
    return [len(c) for c in sorted(nx.connected_components(g), key=len, reverse=True)][:N_COMPONENTS_PT1]


def part1(f: TextIO, n_connections: int = 1_000) -> int:
    nodes = parse_input(f)
    logger.debug(f"{len(nodes)=}")
    logger.trace(f"{nodes=}")
    el = build_limited_edgelist_heap(nodes, n_connections)
    logger.debug(f"{len(el)=}")
    logger.trace(f"{el=}")
    g = nx.from_edgelist(el)
    comps = find_largest_connected_components(g)
    logger.debug(f"{comps=}")
    return reduce(lambda x,y: x*y, comps)


def build_edgelist_heap(nodes: list[Vec3]) -> list[tuple[int, int]]:
    el = [(l2_dist(nodes[i], nodes[j]), (i, j)) for i in range(len(nodes)-1) for j in range(i+1, len(nodes))]
    heapify(el)
    return el


def part2(f: TextIO) -> int:
    nodes = parse_input(f)
    logger.debug(f"{len(nodes)=}")
    logger.trace(f"{nodes=}")
    el = build_edgelist_heap(nodes)
    logger.debug(f"{len(el)=}")
    logger.trace(f"{el=}")
    g = nx.Graph()
    g.add_nodes_from(range(len(nodes)))
    while el:
        _, (i, j) = heappop(el)
        logger.trace(f"{i} <-> {j}")
        g.add_edge(i, j)
        if nx.is_connected(g):
            logger.info(f"Connected graph found: {len(g.edges)=}")
            logger.info(f"Final edge: {nodes[i]} <-> {nodes[j]}")
            return nodes[i].x * nodes[j].x

