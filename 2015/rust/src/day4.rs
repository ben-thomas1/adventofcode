use std::io::Read;
use md5;

pub fn part1(mut input: impl Read) -> i64 {
    let mut buf = Vec::new();
    input.read_to_end(&mut buf).unwrap();

    let mut i = 1;
    loop {
        let mut data = buf.clone();
        data.extend_from_slice(i.to_string().as_bytes());
        let hash = md5::compute(&data);
        if hash[0] == 0 && hash[1] == 0 && hash[2] < 16 {
            break;
        }
        i += 1;
    }
    i
}

pub fn part2(mut input: impl Read) -> i64 {
    let mut buf = Vec::new();
    input.read_to_end(&mut buf).unwrap();

    let mut i = 1;
    loop {
        let mut data = buf.clone();
        data.extend_from_slice(i.to_string().as_bytes());
        let hash = md5::compute(&data);
        if hash[0] == 0 && hash[1] == 0 && hash[2] == 0 {
            break;
        }
        i += 1;
    }
    i
}


#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;


    fn actual_input() -> std::fs::File {
        std::fs::File::open(concat!(env!("CARGO_MANIFEST_DIR"), "/../data/4.txt")).unwrap()
    }

    #[test]
    fn part1_example_abcdef() {
        let input = Cursor::new(b"abcdef");
        let result = part1(input);
        assert_eq!(result, 609_043);
    }

    #[test]
    fn part1_example_pqrstuv() {
        let input = Cursor::new(b"pqrstuv");
        let result = part1(input);
        assert_eq!(result, 1_048_970);
    }

    #[test]
    fn part1_actual_input() {
        let input = actual_input();
        let result = part1(input);
        assert_eq!(result, 117_946);
    }

    #[test]
    fn part2_actual_input() {
        let input = actual_input();
        let result = part2(input);
        assert_eq!(result, 3_938_038);
    }

    #[test]
    fn part1_and_part2_consistency() {
        let input1 = actual_input();
        let input2 = actual_input();

        let p1 = part1(input1);
        let p2 = part2(input2);

        assert!(p2 >= p1);
    }
}

