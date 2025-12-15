use std::io::{BufRead, BufReader, Read};
use std::cmp::min;

use tracing::{trace, instrument};


#[inline]
fn parse_dims(bytes: &[u8]) -> (i64, i64, i64) {
    let mut i = 0;
    
    let mut l = 0;
    while bytes[i] != b'x' {
        l = 10*l + (bytes[i] - b'0') as i64;
        i += 1;
    }
    i += 1;
    
    let mut w = 0;
    while bytes[i] != b'x' {
        w = 10*w + (bytes[i] - b'0') as i64;
        i += 1;
    }
    i += 1;
    
    let mut h = 0;
    while i < bytes.len() && bytes[i] != b'\n' {
        h = 10*h + (bytes[i] - b'0') as i64;
        i += 1;
    }
    (l, w, h)
}

#[instrument]
#[inline]
fn paper_required(l: i64, w: i64, h: i64) -> i64 {
    let side1 = w * h;
    let side2 = w * l;
    let side3 = l * h;

    let out = 2 * (side1 + side2 + side3) + min(min(side1, side2), side3);
    trace!(out);
    out
}

#[instrument]
#[inline]
fn ribbon_required(l: i64, w: i64, h: i64) -> i64 {
    let perim1 = w + h;
    let perim2 = w + l;
    let perim3 = l + h;

    let bow = w * l * h;

    let out = 2 * min(min(perim1, perim2), perim3) + bow;
    trace!(out);
    out
}

pub fn part1(input: impl Read) -> i64 {
    let mut buf = BufReader::new(input);
    let mut line = String::new();
    let mut ribbon = 0;
    while buf.read_line(&mut line).unwrap() != 0 {
        let (l, w, h) = parse_dims(line.as_bytes());
        ribbon += paper_required(l, w, h);
        line.clear();
    }
    ribbon
}

pub fn part2(input: impl Read) -> i64 {
    let mut buf = BufReader::new(input);
    let mut line = String::new();
    let mut ribbon = 0;
    while buf.read_line(&mut line).unwrap() != 0 {
        let (l, w, h) = parse_dims(line.as_bytes());
        ribbon += ribbon_required(l, w, h);
        line.clear();
    }
    ribbon
}



#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    fn run_part1(input: &str) -> i64 {
        part1(Cursor::new(input.as_bytes()))
    }

    fn run_part2(input: &str) -> i64 {
        part2(Cursor::new(input.as_bytes()))
    }

    #[test]
    fn single_present_example() {
        let input = "2x3x4\n";
        assert_eq!(run_part1(input), 58);
        assert_eq!(run_part2(input), 34);
    }

    #[test]
    fn second_example() {
        let input = "1x1x10\n";
        assert_eq!(run_part1(input), 43);
        assert_eq!(run_part2(input), 14);
    }

    #[test]
    fn multiple_presents() {
        let input = "2x3x4\n1x1x10\n";
        assert_eq!(run_part1(input), 58 + 43);
        assert_eq!(run_part2(input), 34 + 14);
    }

    #[test]
    fn many_small_boxes() {
        let input = "1x1x1\n".repeat(1_000);
        assert_eq!(run_part1(&input), 7 * 1_000);
        assert_eq!(run_part2(&input), 5 * 1_000);
    }

    #[test]
    fn large_dimensions() {
        let input = "100x200x300\n";
        let (l, w, h) = (100, 200, 300);
        assert_eq!(run_part1(input), paper_required(l, w, h));
        assert_eq!(run_part2(input), ribbon_required(l, w, h));
    }

    #[test]
    fn no_trailing_newline() {
        let input = "2x3x4";
        assert_eq!(run_part1(input), 58);
        assert_eq!(run_part2(input), 34);
    }

    #[test]
    fn empty_input() {
        let input = "";
        assert_eq!(run_part1(input), 0);
        assert_eq!(run_part2(input), 0);
    }
}
