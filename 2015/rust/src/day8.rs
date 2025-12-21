use std::io::{BufRead, BufReader, Read};

use tracing::{trace, debug, instrument};

#[instrument]
fn count_in_mem_len(line: &str) -> usize {
    let line = line.as_bytes();
    let mut i = 0;
    let mut count = 0;
    while i < line.len() {
        match line[i] {
            b'\\' => {
                match line[i+1] {
                    b'x' => {
                        count += 1;
                        i += 4;
                    },
                    _ => {
                        count += 1;
                        i += 2;
                    }
                }
            },
            _ => {
                count += 1;
                i += 1;
            }
        }
    }
    count -= 2;
    trace!(count);
    count
}

pub fn part1(input: impl Read) -> i64 {
    let reader = BufReader::new(input);
    let mut count_lit = 0;
    let mut count_mem = 0;
    for line in reader.lines().flatten() {
        count_lit += line.len();
        count_mem += count_in_mem_len(line.as_str());
    }
    (count_lit - count_mem) as i64
}

#[instrument]
fn encoded_length(line: &str) -> usize {
    let mut count = 0;
    for b in line.as_bytes() {
        match b {
            b'"' | b'\\' => count += 2,
            _ => count += 1,
        }
    }
    count += 2;
    trace!(count);
    count
}

pub fn part2(input: impl Read) -> i64 {
    let reader = BufReader::new(input);
    let mut count_lit = 0;
    let mut count_enc = 0;
    for line in reader.lines().flatten() {
        let lit = line.len();
        let enc = encoded_length(line.as_str());
        debug!(line);
        debug!(lit);
        debug!(enc);
        count_lit += lit;
        count_enc += enc;
    }
    (count_enc - count_lit) as i64
}


#[cfg(test)]
mod tests {
    
}