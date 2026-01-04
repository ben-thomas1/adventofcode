use std::io::{BufRead, BufReader, Read};

use itertools::Itertools;
use tracing::{debug, trace};


const TARGET: usize = 150;

fn read_containers(input: impl Read) -> Vec<usize> {
    let reader = BufReader::new(input);
    let mut containers = Vec::new();
    for line in reader.lines().flatten() {
        let container_size = line.parse().unwrap();
        containers.push(container_size);
    }
    containers
}

fn update_counts(counts: &mut Vec<usize>, container: usize) {
    for i in (container..counts.len()).rev() {
        if counts[i-container] != 0 {
            counts[i] += counts[i-container];
        }
    }
    trace!("{}: {:?}", container, counts);
}

pub fn part1(input: impl Read) -> i64 {
    let mut counts = vec![0; TARGET+1];
    counts[0] = 1;
    let containers = read_containers(input);
    for container in containers {
        update_counts(&mut counts, container);
    }
    counts[TARGET].try_into().unwrap()
}

pub fn part2(input: impl Read) -> i64 {
    let containers = read_containers(input);
    let mut found = false;
    let mut count = 0;
    for i in 1..containers.len() {
        debug!(i);
        for perm in containers.iter().combinations(i) {
            let sum: usize = perm.iter().copied().sum();
            if sum == TARGET {
                trace!("{:?} ({})", perm, sum);
                found = true;
                count += 1;
            }
        }
        if found {
            break;
        }
    }
    count
}


#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    const EXAMPLE: &str = "20
15
10
5
5
";

    #[test]
    fn test_read_containers() {
        let containers = read_containers(Cursor::new(EXAMPLE.as_bytes()));
        assert_eq!(containers, vec![20, 15, 10, 5, 5]);
    }
}
