use std::{collections::HashSet, io::{BufRead, BufReader, Read}};

use tracing::trace;

fn count_vowels(word: &str) -> u8 {
    let mut n = 0;
    for c in word.chars() {
        if matches!(c, 'a' | 'e' | 'i' | 'o' | 'u') {
            n += 1;
        }
    }
    n
}

fn has_letter_double(word: &str) -> bool {
    let mut chars = word.chars();
    let mut last = chars.next().unwrap();
    for c in chars {
        if c == last {
            return true;
        }
        last = c;
    }
    false
}

fn has_illegal_pair(word: &str) -> bool {
    let pairs = HashSet::from(["ab", "cd", "pq", "xy"]);
    for i in 0..word.len()-1 {
        let pair = &word[i..i+2];
        if pairs.contains(pair) {
            return true;
        }
    }
    false
}

pub fn part1(input: impl Read) -> i64 {
    let buf = BufReader::new(input);
    let mut n = 0;
    for line in buf.lines().flatten() {
        trace!(line);
        let vowels = count_vowels(&line[..]);
        let letter_pair = has_letter_double(&line[..]);
        let illegal_pair = has_illegal_pair(&line[..]);
        if vowels >= 3 && letter_pair && !illegal_pair {
            trace!("Found");
            n += 1;
        }
    }
    n
}

fn has_repeated_pair(bytes: &[u8]) -> bool {
    for i in 0..bytes.len()-2 {
        for j in i+2..bytes.len()-1 {
            if bytes[i] == bytes[j] && bytes[i+1] == bytes[j+1] {
                return true;
            }
        }
    }
    false
}

fn has_bridged_pair(bytes: &[u8]) -> bool {
    for i in 0..bytes.len()-2 {
        if bytes[i] == bytes[i+2] {
            return true;
        }
    }
    false
}

pub fn part2(mut input: impl Read) -> i64 {
    let mut buf =  [0; 16];
    let mut discard = [0; 1];
    let mut n_valid = 0;
    loop {
        let n = input.read(&mut buf).unwrap();
        if n == 0 {
            break;
        }
        input.read(&mut discard).unwrap();
        trace!("{:?}", buf);
        if has_bridged_pair(&buf[..]) && has_repeated_pair(&buf[..]) {
            trace!("Found");
            n_valid += 1;
        }
    }
    n_valid
}


#[cfg(test)]
mod tests {
    use super::*;

    fn run_part1(input: &[&str]) -> i64 {
        let mut s = String::new();
        for line in input {
            s.push_str(line);
            s.push('\n');
        }
        part1(s.as_bytes())
    }

    fn run_part2(input: &[&str]) -> i64 {
        let mut s = String::new();
        for line in input {
            s.push_str(line);
            s.push('\n');
        }
        part2(s.as_bytes())
    }

    #[test]
    fn part1_examples_from_prompt() {
        let input = [
            "ugknbfddgicrmopn",
            "aaa",
            "jchzalrnumimnmhp",
            "haegwjzuvuyypxyu",
            "dvszwmarrgswjxmb",
        ];

        assert_eq!(run_part1(&input), 2);
    }

    #[test]
    fn part1_vowel_count_exactly_three() {
        let input = ["aeixxzzzzzzzzzz"];
        assert_eq!(run_part1(&input), 1);
    }

    #[test]
    fn part1_no_double_letter() {
        let input = ["aeiouabcdefgxyz"];
        assert_eq!(run_part1(&input), 0);
    }

    #[test]
    fn part1_illegal_pairs_detected() {
        let input = [
            "aaaabbbbbbbbbab",
            "ccccddddddddcd",
            "ppqqrrrrrrrrpq",
            "xxyyzzzzzzzzxy",
        ];
        assert_eq!(run_part1(&input), 0);
    }

    #[test]
    fn part1_multiple_valid_lines() {
        let input = [
            "aeiobbcaddeeffga",
            "xazegovxxaaaaaaa",
            "ugknbfddgicrmopn",
        ];
        assert_eq!(run_part1(&input), 3);
    }

    #[test]
    fn part2_examples_from_prompt() {
        let input = [
            "qjhvhtzxzqqjkmpb",
            "xxyxxabcdefghija",
            "uurcxstgmygtbstg",
            "ieodomkazucvgmuy",
        ];
        assert_eq!(run_part2(&input), 2);
    }

    #[test]
    fn part2_repeated_pair_non_overlapping() {
        let input = ["aabcdefgaaqqqqq"];
        assert_eq!(run_part2(&input), 1);
    }

    #[test]
    fn part2_overlapping_pair_not_allowed() {
        let input = ["aaabcdefghijklmn"];
        assert_eq!(run_part2(&input), 0);
    }

    #[test]
    fn part2_bridged_pair_minimal() {
        let input = ["xyxaaaaaaaaaaaa"];
        assert_eq!(run_part2(&input), 1);
    }

    #[test]
    fn part2_requires_both_rules() {
        let input = [
            "abcdefeghiqqqpoo", // bridged, no repeated pair
            "xyaxybcdefghijku", // repeated pair, no bridge
        ];
        assert_eq!(run_part2(&input), 0);
    }

    #[test]
    fn part2_multiple_valid_lines() {
        let input = [
            "qjhvhtzxzqqjkmpb",
            "xxyxxabcdefghij",
            "xyxxyxabcdefghij",
        ];
        assert_eq!(run_part2(&input), 3);
    }
}

