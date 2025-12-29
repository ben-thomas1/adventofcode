use std::{i64, io::{BufRead, BufReader, Read}, cmp::max};

use ahash::AHashMap;
use tracing::{debug, instrument, trace};

use itertools::Itertools;

// #[derive(Debug)]
struct Graph {
    nodes: AHashMap<String, usize>,
    edges: Vec<Vec<i64>>,
}

impl Graph {
    fn new() -> Self {
        Self {
            nodes: AHashMap::new(),
            edges: Vec::new(),
        }
    }

    fn ensure_node(&mut self, name: &str) -> usize {
        if let Some(&id) = self.nodes.get(name) {
            return id;
        }
        let id = self.nodes.len();
        self.nodes.insert(name.to_string(), id);
        for row in &mut self.edges {
            row.push(0);
        }
        self.edges.push(vec![0; id + 1]);
        id
    }

    #[instrument(skip(self))]
    fn calc_happiness(&self, perm: Vec<usize>) -> i64 {
        let mut happiness = 0;
        for pair in perm.windows(2) {
            happiness += self.edges[pair[0]][pair[1]];
            happiness += self.edges[pair[1]][pair[0]];
        }
        happiness += self.edges[perm[perm.len()-1]][perm[0]];
        happiness += self.edges[perm[0]][perm[perm.len()-1]];
        trace!(happiness);
        happiness
    }
}

fn parse_line(line: &str) -> (&str, &str, i64) {
    // Alice would gain 54 happiness units by sitting next to Bob.
    let mut words = line.split_ascii_whitespace();
    let src = words.next().unwrap(); // Alice
    words.next().unwrap(); // would
    let gain_or_lose = words.next().unwrap(); //  gain / lose
    let mut val: i64 = words.next().unwrap().parse().unwrap(); // 54
    if gain_or_lose == "lose" {
        val = -val;
    }
    for _ in 0..6 { // happiness units by sitting next to
        words.next().unwrap();
    }
    let tgt = words.next().unwrap().trim_end_matches('.'); // Bob
    (src, tgt, val)
}

fn parse_input(input: impl Read) -> Graph {
    let mut graph = Graph::new();
    let reader = BufReader::new(input);

    for line in reader.lines().flatten() {
        let (src, tgt, val) = parse_line(&line);

        let src_id = graph.ensure_node(src);
        let tgt_id = graph.ensure_node(tgt);

        graph.edges[src_id][tgt_id] = val;
    }

    graph
}


pub fn part1(input: impl Read) -> i64 {
    let graph = parse_input(input);
    debug!("{:?}", graph.nodes);
    for row in graph.edges.iter() {
        debug!("{:?}", row);
    }
    let mut max_happiness = i64::MIN;
    let perms = (0..graph.nodes.len()).permutations(graph.nodes.len());
    for perm in perms {
        max_happiness = max(max_happiness, graph.calc_happiness(perm));
    }
    max_happiness
}

pub fn part2(input: impl Read) -> i64 {
    let mut graph = parse_input(input);
    graph.ensure_node("me");
    debug!("{:?}", graph.nodes);
    for row in graph.edges.iter() {
        debug!("{:?}", row);
    }
    let mut max_happiness = i64::MIN;
    let perms = (0..graph.nodes.len()).permutations(graph.nodes.len());
    for perm in perms {
        max_happiness = max(max_happiness, graph.calc_happiness(perm));
    }
    max_happiness
}


#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    const EXAMPLE: &str = "Alice would gain 54 happiness units by sitting next to Bob.
Alice would lose 79 happiness units by sitting next to Carol.
Alice would lose 2 happiness units by sitting next to David.
Bob would gain 83 happiness units by sitting next to Alice.
Bob would lose 7 happiness units by sitting next to Carol.
Bob would lose 63 happiness units by sitting next to David.
Carol would lose 62 happiness units by sitting next to Alice.
Carol would gain 60 happiness units by sitting next to Bob.
Carol would gain 55 happiness units by sitting next to David.
David would gain 46 happiness units by sitting next to Alice.
David would lose 7 happiness units by sitting next to Bob.
David would gain 41 happiness units by sitting next to Carol.
";

    fn run_part1(input: &str) -> i64 {
        part1(Cursor::new(input.as_bytes()))
    }

    #[test]
    fn part1_example() {
        assert_eq!(run_part1(EXAMPLE), 330);
    }

    #[test]
    fn test_parse_line() {
        let (src, tgt, val) = parse_line("Alice would gain 54 happiness units by sitting next to Bob.");
        assert_eq!(src, "Alice");
        assert_eq!(tgt, "Bob");
        assert_eq!(val, 54);

        let (src, tgt, val) = parse_line("Alice would lose 79 happiness units by sitting next to Carol.");
        assert_eq!(src, "Alice");
        assert_eq!(tgt, "Carol");
        assert_eq!(val, -79);
    }
}
