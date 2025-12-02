use std::fs::File;
use std::io::{BufRead, BufReader};
use std::collections::HashMap;


fn main() {
    let path: &str = "../data/1.txt";
    let file: File = File::open(&path).unwrap();
    let reader = BufReader::new(file);

    let mut vec: Vec<i32> = Vec::new();
    let mut counts: HashMap<i32, i32> = HashMap::new();


    for line in reader.lines() {
        let vals: Vec<i32> = line
            .unwrap()
            .split_whitespace()
            .filter_map(|val| val.parse::<i32>().ok())
            .collect();
        
        if vals.len() == 2 {
            vec.push(vals[0]);
            let count = counts.entry(vals[1]).or_insert(0);
                *count += 1;
        }
    }

    let mut sim_score: i32 = 0;

    for val in vec {
        sim_score += val * counts.get(&val).unwrap_or(&0);
    }
    println!("{}", sim_score);
}
