use std::io::Read;

use tracing::{info, trace};


const MUL: u64 = 252_533;
const MOD: u64 = 33_554_393;


fn parse_input(mut input: impl Read) -> (u32, u32) {
    let mut s = String::new();
    input.read_to_string(&mut s).unwrap();
    let (x, y) = s.split_once(' ').unwrap();
    (x.parse().unwrap(), y.parse().unwrap())
}

fn get_seq_idx(x: u32, y: u32) -> u32 {
    let step = y + x - 1;
    let rev_offset = x - 1;
    step * (step+1) / 2 - rev_offset
} 

pub fn part1(input: impl Read) -> i64 {
    let (x, y) = parse_input(input);
    let idx = get_seq_idx(x, y);
    info!(x, y, idx);
    let mut val = 2015_11_25;
    for i in 1..idx {
        val = (val * MUL) % MOD;
        trace!(i, val);
    }
    val.try_into().unwrap()
}

pub fn part2(mut _input: impl Read) -> i64 {
    0
}


#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_get_seq_idx() {
        assert_eq!(get_seq_idx(1, 1), 1);
        assert_eq!(get_seq_idx(2, 1), 2);
        assert_eq!(get_seq_idx(1, 2), 3);
        assert_eq!(get_seq_idx(3, 1), 4);
        assert_eq!(get_seq_idx(2, 2), 5);
        assert_eq!(get_seq_idx(1, 3), 6);
        assert_eq!(get_seq_idx(4, 1), 7);
        assert_eq!(get_seq_idx(3, 2), 8);
        assert_eq!(get_seq_idx(2, 3), 9);
        assert_eq!(get_seq_idx(1, 4), 10);
        assert_eq!(get_seq_idx(5, 1), 11);
        assert_eq!(get_seq_idx(4, 2), 12);
        assert_eq!(get_seq_idx(3, 3), 13);
        assert_eq!(get_seq_idx(2, 4), 14);
        assert_eq!(get_seq_idx(1, 5), 15);
        assert_eq!(get_seq_idx(6, 1), 16);
        assert_eq!(get_seq_idx(5, 2), 17);
        assert_eq!(get_seq_idx(4, 3), 18);
        assert_eq!(get_seq_idx(3, 4), 19);
        assert_eq!(get_seq_idx(2, 5), 20);
        assert_eq!(get_seq_idx(1, 6), 21);
    }
}


