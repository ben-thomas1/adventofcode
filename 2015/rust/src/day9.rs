use std::{cmp::{max, min}, collections::HashMap, i64, io::{BufRead, BufReader, Read}};

use tracing::{debug, instrument, trace};


const GRAPH_SIZE: usize = 8;

fn parse_graph(input: impl Read) -> Box<[[Option<usize>; GRAPH_SIZE] ;GRAPH_SIZE]>{
    let mut map = HashMap::new();
    let mut idx = 0;
    let mut mat = Box::new([[None; GRAPH_SIZE]; GRAPH_SIZE]);
    let reader = BufReader::new(input);
    for line in reader.lines().flatten() {
        let mut parts = line.split_ascii_whitespace();
        let src = parts.next().unwrap();
        parts.next().unwrap();
        let tgt = parts.next().unwrap();
        parts.next().unwrap();
        let dist = parts.next().unwrap().parse().unwrap();
        
        if !map.contains_key(src) {
            map.insert(src.to_string(), idx);
            idx += 1;
        }
        if !map.contains_key(tgt) {
            map.insert(tgt.to_string(), idx);
            idx += 1;
        }
        mat[map[src]][map[tgt]] = Some(dist);
        mat[map[tgt]][map[src]] = Some(dist);
    }
    mat
}

pub fn permutations(n: usize) -> Vec<Vec<usize>> {
    let mut result = Vec::new();
    let mut current: Vec<usize> = (0..n).collect();
    permute(&mut current, 0, &mut result);
    result
}

fn permute(a: &mut [usize], start: usize, out: &mut Vec<Vec<usize>>) {
    if start == a.len() {
        out.push(a.to_vec());
        return;
    }
    for i in start..a.len() {
        a.swap(start, i);
        permute(a, start+1, out);
        a.swap(start, i);
    }
}

#[instrument(skip(graph))]
fn calculate_distance(graph: &[[Option<usize>; GRAPH_SIZE]; GRAPH_SIZE], perm: &[usize]) -> i64 {
    let mut dist = 0;
    for i in 0..perm.len()-1 {
        trace!("{} -> {}: {}", perm[i], perm[i+1], graph[perm[i]][perm[i+1]].unwrap());
        match graph[perm[i]][perm[i+1]] {
            Some(val) => dist += val,
            None => unreachable!(
                "Graph should be fully connected with no self loops. {} -> {}: None", perm[i], perm[i+1]
            ),
        }
    }
    debug!(dist);
    dist.try_into().unwrap()
}

pub fn part1(input: impl Read) -> i64 {
    let mat = parse_graph(input);
    for row in *mat {
        debug!("{:?}", row);
    }
    let mut min_dist = i64::MAX;
    for perm in permutations(GRAPH_SIZE) {
        min_dist = min(min_dist, calculate_distance(&mat, &perm));
    }
    min_dist
}

pub fn part2(input: impl Read) -> i64 {
    let mat = parse_graph(input);
    for row in *mat {
        debug!("{:?}", row);
    }
    let mut max_dist = 0;
    for perm in permutations(GRAPH_SIZE) {
        max_dist = max(max_dist, calculate_distance(&mat, &perm));
    }
    max_dist
}


#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    #[test]
    fn test_permutations() {
        let perms = permutations(3);
        assert_eq!(perms.len(), 6); // 3! = 6

        let perms = permutations(4);
        assert_eq!(perms.len(), 24); // 4! = 24
    }
}

