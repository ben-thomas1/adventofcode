use std::io::{BufReader, Read};
use std::collections::HashSet;

use tracing::{debug, trace};


static BUF_CAP: usize = 0x1000;


pub fn part1(mut input: impl Read) -> i64 {
    let mut buf = [0u8; BUF_CAP];
    let mut set = HashSet::new();
    set.insert((0, 0));
    let (mut x, mut y) = (0, 0);
    loop {
        let n = input.read(&mut buf).expect("Read failed");
        debug!("Read {n} bytes into buffer");
        if n == 0 {
            break;
        }
        for &b in &buf[..n] {
            trace!("{}, ({x}, {y})", b as char);
            match b {
                b'^' => y -= 1,
                b'v' => y += 1,
                b'<' => x -= 1,
                b'>' => x += 1,
                _ => panic!("Invalid input"),
            }
            set.insert((x, y));
        }
    }
    set.len().try_into().unwrap()
}


pub fn part2(input: impl Read) -> i64 {
    let reader = BufReader::new(input);
    let n = 2;
    let mut houses = HashSet::new();
    houses.insert((0, 0));
    let mut santas = vec![(0, 0); n];
    for (i, b) in reader.bytes().flatten().enumerate() {
        match b {
            b'^' => santas[i%n].1 -= 1,
            b'v' => santas[i%n].1 += 1,
            b'<' => santas[i%n].0 -= 1,
            b'>' => santas[i%n].0 += 1,
            _ => panic!("Invalid input"),
        }
        houses.insert(santas[i%n]);
    }
    houses.len().try_into().unwrap()
}


#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    fn run_part1(s: &str) -> i64 {
        part1(Cursor::new(s.as_bytes()))
    }

    fn run_part2(s: &str) -> i64 {
        part2(Cursor::new(s.as_bytes()))
    }

    #[test]
    fn part1_empty_input() {
        assert_eq!(run_part1(""), 1);
    }

    #[test]
    fn part1_single_move() {
        assert_eq!(run_part1(">"), 2);
        assert_eq!(run_part1("^"), 2);
    }

    #[test]
    fn part1_examples() {
        assert_eq!(run_part1(">"), 2);
        assert_eq!(run_part1("^>v<"), 4);
        assert_eq!(run_part1("^v^v^v^v^v"), 2);
    }

    #[test]
    fn part1_straight_line() {
        assert_eq!(run_part1(">>>>"), 5);
        assert_eq!(run_part1("<<<<"), 5);
    }

    #[test]
    fn part1_back_and_forth() {
        assert_eq!(run_part1("<>"), 2);
        assert_eq!(run_part1("<><><>"), 2);
    }

    #[test]
    fn part2_empty_input() {
        assert_eq!(run_part2(""), 1);
    }

    #[test]
    fn part2_single_move() {
        assert_eq!(run_part2(">"), 2);
    }

    #[test]
    fn part2_examples() {
        assert_eq!(run_part2("^v"), 3);
        assert_eq!(run_part2("^>v<"), 3);
        assert_eq!(run_part2("^v^v^v^v^v"), 11);
    }

    #[test]
    fn part2_straight_line() {
        assert_eq!(run_part2(">>>>"), 3);
        assert_eq!(run_part2("<<<<"), 3);
    }

    #[test]
    fn part2_alternating_square() {
        assert_eq!(run_part2("^>v<^>v<"), 3);
    }

    #[test]
    fn part1_and_part2_diverge_as_expected() {
        let input = "^v";
        assert_eq!(run_part1(input), 2);
        assert_eq!(run_part2(input), 3);
    }

    #[test]
    fn regression_known_answers() {
        let input = include_str!("../../data/3.txt");
        assert_eq!(run_part1(input), 2592);
        assert_eq!(run_part2(input), 2360);
    }
}

