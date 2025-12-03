use std::io::{self, BufRead, BufReader};

use aoc2025::three;

fn main() {
    let reader = BufReader::new(io::stdin());
    let mut joltage: u32 = 0;
    for line in reader.lines().flatten() {
        let bank_joltage = three::joltage_from_bank(line.trim_end());
        joltage += bank_joltage as u32;
    }
    println!("{joltage}");
}
