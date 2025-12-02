use std::fs::File;
use std::io::{BufRead, BufReader};


fn main() {
    let path: &str = "../data/1.txt";
    let file: File = File::open(&path).unwrap();
    let reader = BufReader::new(file);

    let mut l1: Vec<i32> = Vec::new();
    let mut l2: Vec<i32> = Vec::new();

    let mut sum: i32 = 0;

    for line in reader.lines() {
        let vals: Vec<i32> = line
            .unwrap()
            .split_whitespace()
            .filter_map(|val| val.parse::<i32>().ok())
            .collect();
        
        if vals.len() == 2 {
            l1.push(vals[0]);
            l2.push(vals[1]);
        }
    }
    
    l1.sort();
    l2.sort();

    for i in 0..l1.len() {
        sum += (l1[i] - l2[i]).abs();
    }

    println!("{}", sum);
}
