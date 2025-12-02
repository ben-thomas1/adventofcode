extern crate regex;

use std::fs::File;
use std::io::{BufRead, BufReader};

use regex::Regex;


fn main() {
    let path: &str = "../data/3.txt";
    let file: File = File::open(&path).unwrap();
    let reader: BufReader<std::fs::File> = BufReader::new(file);

    let re: Regex = Regex::new(r"mul\(([0-9]{1,3}),([0-9]{1,3})\)").expect("Invalid regex");

    let mut text: String;
    let mut a: i32;
    let mut b: i32;

    let mut s: i32 = 0;

    for line in reader.lines() {
        text = line.expect("Could not read line");
        for caps in re.captures_iter(&text) {
            a = caps[1].parse::<i32>().expect("Could not parse to i32");
            b = caps[2].parse::<i32>().expect("Could not parse to i32");

            s += a * b;
        }
    }
    println!("{s}");
}
