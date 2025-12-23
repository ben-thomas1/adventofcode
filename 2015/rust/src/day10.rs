use std::io::Read;
use std::fmt::Write;

use tracing::{debug, instrument, trace, info};


const N_ITERS_PT1: usize = 40;
const N_ITERS_PT2: usize = 50;


#[instrument(skip(out))]
fn rle(s: &str, out: &mut String) {
    let mut chars = s.chars();
    let mut curr = chars.next().unwrap();
    let mut count = 1;
    for c in chars {
        trace!("{}", c);
        if c == curr {
            count += 1;
        } else {
            write!(out, "{}{}", count, curr).unwrap();
            trace!(out);
            count = 1;
            curr = c;
        };
    }
    write!(out, "{}{}", count, curr).unwrap();
    debug!("len={}", out.len());
}

pub fn part1(mut input: impl Read) -> i64 {
    let mut s_prev = String::new();
    input.read_to_string(&mut s_prev).unwrap();
    let mut s_curr = String::new();
    let mut out = 0;
    for i in 0..N_ITERS_PT1 {
        info!("Running iteration {i}");
        rle(&s_prev, &mut s_curr);
        out = s_curr.len().try_into().unwrap();
        (s_prev, s_curr) = (s_curr, s_prev);
        s_curr.clear();
    }
    out
}

pub fn part2(mut input: impl Read) -> i64 {
    let mut s_prev = String::new();
    input.read_to_string(&mut s_prev).unwrap();
    let mut s_curr = String::new();
    let mut out = 0;
    for i in 0..N_ITERS_PT2 {
        info!("Running iteration {i}");
        rle(&s_prev, &mut s_curr);
        out = s_curr.len().try_into().unwrap();
        (s_prev, s_curr) = (s_curr, s_prev);
        s_curr.clear();
    }
    out
}


#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_rle() {
        let mut out = String::new();
        rle("1", &mut out);
        assert_eq!(out, "11");

        out.clear();
        rle("11", &mut out);
        assert_eq!(out, "21");

        out.clear();
        rle("21", &mut out);
        assert_eq!(out, "1211");

        out.clear();
        rle("1211", &mut out);
        assert_eq!(out, "111221");

        out.clear();
        rle("111221", &mut out);
        assert_eq!(out, "312211");
    }
}
