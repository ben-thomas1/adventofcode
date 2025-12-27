use std::io::Read;
use std::collections::HashSet;

use tracing::{error, instrument, trace, warn};



// Passwords must include one increasing straight of at least three letters, like abc, bcd, cde, and so on, up to xyz. They cannot skip letters; abd doesn't count.
fn contains_running_triple(passwd: &str) -> bool {
    let bytes = passwd.as_bytes();
    for wind in bytes.windows(3) {
        if wind[0] + 1 == wind[1] && wind[1] + 1 == wind[2] {
            return true;
        }
    }
    false
}

// Passwords may not contain the letters i, o, or l, as these letters can be mistaken for other characters and are therefore confusing.
fn contains_iol(passwd: &str) -> bool {
    for c in passwd.chars() {
        if matches!(c, 'i' | 'o' | 'l') {
            return true
        }
    }
    false
}

// Passwords must contain at least two different, non-overlapping pairs of letters, like aa, bb, or zz.
fn contains_pair_of_pairs(passwd: &str) -> bool {
    let bytes = passwd.as_bytes();
    let mut seen = HashSet::new();
    let mut i = 0;

    while i + 1 < bytes.len() {
        if bytes[i] == bytes[i + 1] {
            seen.insert(bytes[i]);
            i += 2;
        } else {
            i += 1;
        }
    }

    seen.len() >= 2
}

#[instrument]
fn increment_str(passwd: &mut str) {
    let bytes = unsafe { passwd.as_bytes_mut() };

    for b in bytes.iter_mut().rev() {
        while *b != b'z' {
            *b += 1;
            trace!(passwd);
            return;
        }
        *b = b'a';
    }
}

fn find_next_pass(passwd: &mut str) {
    let n_iters = 26u64.pow(passwd.len().try_into().unwrap());
    let mut i: u64 = 0;
    loop {
        if i % 10_000_000 == 0 {
            warn!("Running iteration: {} / {} ({}%). passwd={}", i, n_iters, i as f32 / n_iters as f32 * 100f32, passwd);
        }
        i += 1;
        increment_str(passwd);
        if !contains_iol(&passwd) && contains_running_triple(&passwd) && contains_pair_of_pairs(&passwd) {
            return;
        }
    };
}

pub fn part1(mut input: impl Read) -> i64 {
    let mut passwd = String::new();
    input.read_to_string(&mut passwd).unwrap();
    find_next_pass(&mut passwd);
    error!("Next pass: {}", passwd);
    0
}

pub fn part2(mut input: impl Read) -> i64 {
    let mut passwd = String::new();
    input.read_to_string(&mut passwd).unwrap();
    find_next_pass(&mut passwd);
    error!("Next pass: {}", passwd);
    find_next_pass(&mut passwd);
    error!("Next next pass: {}", passwd);
    0
}


#[cfg(test)]
mod tests {
    use super::*;

    macro_rules! table_test {
        (
            $test_name:ident,
            $func:ident,
            { $( $input:expr => $expected:expr ),+ $(,)? }
        ) => {
            #[test]
            fn $test_name() {
                for (input, expected) in [
                    $( ($input, $expected), )+
                ] {
                    assert_eq!(
                        $func(input),
                        expected,
                        "input = {:?}",
                        input
                    );
                }
            }
        };
    }

    table_test!(
        test_contains_running_triple,
        contains_running_triple,
        {
            "abcde"   => true,
            "xxbcdyy" => true,
            "zzwxy"   => true,
            "abcdef"  => true,
            "abdfgi"  => false,
            "abdxy"   => false,
            "aaabbb"  => false,
            "abbccdd" => false,
        }
    );

    table_test!(
        test_contains_iol,
        contains_iol,
        {
            "abcdiq" => true,
            "abcdoq" => true,
            "abcdlq" => true,
            "mnopqr" => true,
            "helloz" => true,
            "oilzzz" => true,
            "aaaaa"  => false,
            "abcdefghjkmnpqrstuvwxyz" => false,
        }
    );

    table_test!(
        test_contains_pair_of_pairs,
        contains_pair_of_pairs,
        {
            "aabb"     => true,
            "aaqqbb"   => true,
            "abcdffaa" => true,
            "aauyfhbb" => true,
            "aaa"      => false,
            "aaaa"     => false,
            "abcdd"    => false,
            "ababab"   => false,
        }
    );
}

