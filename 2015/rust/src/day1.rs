use std::io::{Read};

use tracing::{trace, debug};

pub fn part1(mut input: impl Read) -> i64 {
    let mut floor = 0;
    let mut buf = [0u8; 0x1000];
    loop {
        let n = input.read(&mut buf).expect("read failed");
        debug!("Read {n} bytes into buffer");
        if n == 0 {
            break;
        }
        for &b in &buf[..n] {
            match b {
                b'(' => {
                    trace!("Incrementing floor: {}", floor);
                    floor += 1;
                },
                b')' => {
                    trace!("Decrementing floor: {}", floor);
                    floor -= 1;
                },
                b'\n' | b'\r' => {}
                _ => panic!("Invalid input"),
            }
        }
    }
    floor
}

pub fn part2(mut input: impl Read) -> i64 {
    let mut floor = 0;
    let mut buf = [0u8; 0x1000];
    let mut i: i64 = 1;
    loop {
        let n = input.read(&mut buf).expect("read failed");
        debug!("Read {n} bytes into buffer");
        if n == 0 {
            break;
        }
        for &b in &buf[..n] {
            match b {
                b'(' => {
                    trace!("Incrementing floor: {}", floor);
                    floor += 1;
                },
                b')' => {
                    trace!("Decrementing floor: {}", floor);
                    floor -= 1;
                },
                b'\n' | b'\r' => {}
                _ => panic!("Invalid input"),
            }
        }
        if floor < 0 {
            return (i+1).try_into().unwrap();
        }
        i += 1;
    }
    0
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
    fn part1_example_1() {
        assert_eq!(run_part1("(())"), 0);
        assert_eq!(run_part1("()()"), 0);
    }

    #[test]
    fn part1_example_2() {
        assert_eq!(run_part1("((("), 3);
        assert_eq!(run_part1("(()(()("), 3);
    }

    #[test]
    fn part1_example_3() {
        assert_eq!(run_part1("))("), -1);
        assert_eq!(run_part1(")())())"), -3);
    }

    #[test]
    fn empty_input() {
        assert_eq!(run_part1(""), 0);
        assert_eq!(run_part2(""), 0);
    }
}

