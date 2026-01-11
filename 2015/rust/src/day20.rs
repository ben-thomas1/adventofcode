use std::io::Read;

use tracing::{info, instrument, trace};


fn parse_input(mut input: impl Read) -> u32 {
    let mut s = String::new();
    input.read_to_string(&mut s).unwrap();
    s.trim().parse().unwrap()
}

#[instrument]
fn calc_presents(num: u32) -> u32 {
    if num == 1 {
        return 10;
    }
    let mut presents = 0;
    let mut i = 1;
    let mut end = num;
    while i < end {
        if num % i == 0 {
            let d = num / i;
            presents += i;
            if i != d {
                presents += d;
            }
            end = d;
        }
        i += 1;
    }
    presents *= 10;
    trace!(presents);
    presents
}

#[instrument]
fn calc_presents_50(num: u32) -> u32 {
    if num == 1 {
        return 11;
    }
    let mut presents = 0;
    let mut i = 1;
    let mut end = num;
    while i < end {
        if num % i == 0 {
            let d = num / i;
            if d <= 50 {
                presents += i;
            }
            if i <= 50 && i != d {
                presents += d;
            }
            end = d;
        }
        i += 1;
    }
    presents *= 11;
    trace!(presents);
    presents
}

pub fn part1(input: impl Read) -> i64 {
    let target = parse_input(input);
    info!(target);
    let mut i = 1;
    loop {
        let presents = calc_presents(i);
        if i % 10_000 == 0 {
            info!(i, presents);
        }
        if presents >= target {
            return i.into();
        }
        i += 1;
    }
}

pub fn part2(input: impl Read) -> i64 {
    let target = parse_input(input);
    info!(target);
    let mut i = 1;
    loop {
        let presents = calc_presents_50(i);
        if i % 10_000 == 0 {
            info!(i, presents);
        }
        if presents >= target {
            return i.into();
        }
        i += 1;
    }
}


#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_calc_presents() {
        assert_eq!(calc_presents(1), 10);
        assert_eq!(calc_presents(2), 30);
        assert_eq!(calc_presents(3), 40);
        assert_eq!(calc_presents(4), 70);
        assert_eq!(calc_presents(5), 60);
        assert_eq!(calc_presents(6), 120);
        assert_eq!(calc_presents(7), 80);
        assert_eq!(calc_presents(8), 150);
        assert_eq!(calc_presents(9), 130);
        assert_eq!(calc_presents(51), 720);
    }
    
    #[test]
    fn test_calc_presents_50() {
        assert_eq!(calc_presents_50(1), 11);
        assert_eq!(calc_presents_50(2), 33);
        assert_eq!(calc_presents_50(3), 44);
        assert_eq!(calc_presents_50(4), 77);
        assert_eq!(calc_presents_50(5), 66);
        assert_eq!(calc_presents_50(6), 132);
        assert_eq!(calc_presents_50(7), 88);
        assert_eq!(calc_presents_50(8), 165);
        assert_eq!(calc_presents_50(9), 143);
        assert_eq!(calc_presents_50(51), 781);
    }
}
