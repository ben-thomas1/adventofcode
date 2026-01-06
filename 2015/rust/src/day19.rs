use std::io::{BufRead, BufReader, Read};

use ahash::{HashMap, HashSet};
use tracing::{info, trace};

#[derive(Debug)]
struct Solution {
    mappings: HashMap<String, Vec<String>>,
    molecules: HashSet<String>,
}

impl Solution {
    fn from_file(input: impl Read) -> Self {
        let reader = BufReader::new(input);
        let mut lines = reader.lines();

        let mut mappings: HashMap<String, Vec<String>> = HashMap::default();

        while let Some(line) = lines.next() {
            let line = line.unwrap();
            if line.is_empty() {
                break;
            }

            let (key, val) = line.split_once(" => ").unwrap();
            mappings.entry(key.to_string()).or_default().push(val.to_string());
        }

        let molecule = lines.next().unwrap().unwrap();
        let mut molecules = HashSet::default();
        molecules.insert(molecule);

        Self { mappings, molecules }
    }

    fn step(&mut self) {
        let mut next_molecules = HashSet::default();

        for mol in &self.molecules {
            for (key, vals) in &self.mappings {
                for val in vals {
                    for new_molecule in Replace::new(mol, key, val) {
                        next_molecules.insert(new_molecule);
                    }
                }
            }
        }

        self.molecules = next_molecules;
    }
}

struct Replace<'a> {
    mol: &'a str,
    key: &'a str,
    val: &'a str,
    positions: Vec<usize>,
    index: usize,
}

impl<'a> Replace<'a> {
    fn new(mol: &'a str, key: &'a str, val: &'a str) -> Self {
        let positions = mol
            .match_indices(key)
            .map(|(i, _)| i)
            .collect();

        Self {
            mol,
            key,
            val,
            positions,
            index: 0,
        }
    }
}

impl Iterator for Replace<'_> {
    type Item = String;

    fn next(&mut self) -> Option<Self::Item> {
        if self.index >= self.positions.len() {
            return None;
        }

        let pos = self.positions[self.index];
        self.index += 1;

        let mut result = String::new();
        result.push_str(&self.mol[..pos]);
        result.push_str(self.val);
        result.push_str(&self.mol[pos + self.key.len()..]);

        Some(result)
    }
}

pub fn part1(input: impl Read) -> i64 {
    let mut sol = Solution::from_file(input);
    sol.step();
    sol.molecules.len() as i64
}

pub fn part2(input: impl Read) -> i64 {
    let sol = Solution::from_file(input);

    let mut target = sol.molecules.into_iter().next().unwrap();

    let mut reverse_rules: Vec<(String, String)> = Vec::new();
    for (src, dsts) in &sol.mappings {
        for dst in dsts {
            reverse_rules.push((dst.clone(), src.clone()));
        }
    }

    reverse_rules.sort_by_key(|(from, _)| std::cmp::Reverse(from.len()));

    let mut steps = 0;

    while target != "e" {
        let mut replaced = false;

        for (from, to) in &reverse_rules {
            if let Some(pos) = target.find(from) {
                let mut next = String::new();
                next.push_str(&target[..pos]);
                next.push_str(to);
                next.push_str(&target[pos + from.len()..]);

                target = next;
                steps += 1;
                replaced = true;

                trace!("step {} -> {}", steps, target);
                break;
            }
        }

        if !replaced {
            panic!("stuck while reducing molecule");
        }
    }

    info!("reached e in {} steps", steps);
    steps
}


#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    const EXAMPLE1: &str = "H => HO
H => OH
O => HH

HOH
";

    const EXAMPLE2: &str = "H => HO
H => OH
O => HH

HOHOHO
";

    #[test]
    fn part1_example1() {
        let result = part1(Cursor::new(EXAMPLE1.as_bytes()));
        assert_eq!(result, 4);
    }

    #[test]
    fn part1_example2() {
        let result = part1(Cursor::new(EXAMPLE2.as_bytes()));
        assert_eq!(result, 7);
    }
}
