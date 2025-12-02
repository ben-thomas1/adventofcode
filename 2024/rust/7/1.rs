use std::fs::File;
use std::env;
use std::io::{BufRead, BufReader};


fn print_type<T>(_: &T) { 
    println!("{:?}", std::any::type_name::<T>());
}

fn parse_line(text: String) -> (i64, Vec<i64>) {
    let mut parts = text.split(':');

    let tgt = parts
        .next()
        .unwrap()
        .trim()
        .parse::<i64>()
        .unwrap();

    let vals = parts
        .next()
        .unwrap()
        .split_whitespace()
        .map(|s| s.parse::<i64>())
        .collect::<Result<Vec<i64>, _>>()
        .unwrap();

    (tgt, vals)
}

fn evaluate(tgt: i64, vals: Vec<i64>, curr_tot: i64) -> i8 {

    if curr_tot == tgt {
        return 1;
    }
    if vals.len() == 0 {
        return 0;
    }

    if evaluate(tgt, vals[1..].to_vec(), curr_tot+vals[0]) == 1 {
        return 1;
    }
    if evaluate(tgt, vals[1..].to_vec(), curr_tot*vals[0]) == 1 {
        return 1;
    }
    return 0;
}


fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 2 {
        panic!("Usage: {} [PATH]", args[0]);
    }

    let path: &String = &args[1];
    let file: File = File::open(&path).unwrap();
    let reader: BufReader<std::fs::File> = BufReader::new(file);

    let mut text: String;

    let mut tgt: i64;
    let mut vals: Vec<i64>;

    let mut s: i64 = 0;

    for line in reader.lines() {
        text = line.expect("Could not read line");
        (tgt, vals) = parse_line(text);
        if evaluate(tgt, vals.clone(), 0) == 1 {
            println!("Valid - {tgt} - {vals:?}");
        } else {
            println!("Invalid - {tgt} - {vals:?}");
        }
    }
}

