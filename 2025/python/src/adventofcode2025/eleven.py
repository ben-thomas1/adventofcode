from typing import TextIO
from functools import reduce, lru_cache

import networkx as nx
from loguru import logger


def parse_adj_list(f: TextIO) -> dict[str, list[str]]:
    d = {}
    for line in f:
        key, vals = line.strip().split(':')
        vals = vals.strip().split()
        if key in d:
            raise KeyError("key already exists")
        d[key] = vals
    return d

def build_graph(adj_dict: dict[str, list[str]]) -> nx.DiGraph:
    g = nx.from_dict_of_lists(adj_dict, create_using=nx.DiGraph)
    logger.info(g)
    return g

def draw(f: TextIO) -> None:
    adj_dict = parse_adj_list(f)
    g = build_graph(adj_dict)
    logger.debug(g.nodes)
    logger.debug(g.edges)
    pydot_graph = nx.nx_pydot.to_pydot(g)
    pydot_graph.set_rankdir("LR")
    pydot_graph.set_splines("true")
    pydot_graph.set_dpi(150)
    for node in pydot_graph.get_nodes():
        node.set_shape("box")
        node.set_fontsize("10")
        node.set_style("rounded,filled")
        node.set_fillcolor("#e8e8ff")
    for edge in pydot_graph.get_edges():
        edge.set_arrowsize("0.6")
    pydot_graph.write_svg("graph.svg")

def shortest_path(g: nx.DiGraph, src: str, dst: str) -> int:
    try:
        path_len = nx.shortest_path_length(g, src, dst)
        logger.debug(f"Shortest path {src} -> {dst}: {path_len}")
    except nx.NetworkXNoPath:
        logger.debug(f"No path {src} -> {dst}")
        path_len = 0
    return path_len

# def count_paths(g: nx.DiGraph, src: str, dst: str) -> int:
#     n_paths = 0
#     logger.info(f"Counting npaths between {src} -> {dst}")
#     for _ in tqdm(nx.all_simple_paths(g, src, dst)):
#         n_paths += 1
#     logger.info(f"Npaths from {src} -> {dst}: {n_paths}")
#     return n_paths

def count_paths(g: nx.DiGraph, src: str, dst: str) -> int:
    @lru_cache(None)
    def dp(u: str, dst: str) -> int:
        if u == dst:
            return 1
        return sum(dp(v, dst) for v in g.successors(u))

    if not nx.has_path(g, src, dst):
        return 0
    return dp(src, dst)

def part1(f: TextIO) -> int:
    adj_dict = parse_adj_list(f)
    g = build_graph(adj_dict)
    return count_paths(g, "you", "out")

def part2(f: TextIO) -> int:
    adj_dict = parse_adj_list(f)
    g = build_graph(adj_dict)
    node_path = ["svr", "fft", "dac", "out"]
    return reduce(
        lambda x, y: x*y,
        map(
            lambda x: count_paths(g, x[0], x[1]),
            zip(node_path[:-1], node_path[1:]),
        ),
        1,
    )
