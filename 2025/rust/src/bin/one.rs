use std::io::{self, BufRead, BufReader};

fn main() {
    let reader = BufReader::new(io::stdin());
    let mut dial: i16 = 50;
    let mut count = 0u32;

    for line in reader.lines() {
        let line = match line {
            Ok(l) => l,
            Err(_) => continue,
        };

        let mut chars = line.chars();

        let dir = match chars.next() {
            Some(c) => c,
            None => continue,
        };

        let val: i16 = match chars.as_str().parse() {
            Ok(v) => v,
            Err(_) => continue,
        };

        match dir {
            'L' => dial -= val,
            'R' => dial += val,
            _ => continue,
        }

        dial = dial.rem_euclid(100);

        if dial == 0 {
            count += 1;
        }
    }

    println!("{count}");
}
