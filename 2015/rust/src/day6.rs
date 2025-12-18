use std::io::{BufRead, BufReader, Read};
use std::cmp::{min, max};


const DIM_X: usize = 1_000;
const DIM_Y: usize = 1_000;

#[derive(Debug)]
enum Action {
    On,
    Off,
    Toggle,
}

#[derive(Debug)]
struct Rectangle {
    x1: usize,
    x2: usize,
    y1: usize,
    y2: usize,
}

#[derive(Debug)]
struct Instruction {
    act: Action,
    rect: Rectangle,
}

struct Grid {
    grid: [[u8; DIM_X]; DIM_Y],
}

impl Grid {
    fn new() -> Self {
        let grid = [[0u8; DIM_X]; DIM_Y];
        Self { grid }
    }

    fn count(&self) -> u32 {
        self.grid
            .iter()
            .flat_map(|r| r.iter())
            .filter(|&&e| e == 1)
            .count() as u32
    }

    fn sum(&self) -> u32 {
        self.grid
            .iter()
            .flat_map(|r| r.iter())
            .map(|&e| e as u32)
            .sum()
    }

    fn turn_on(&mut self, rect: &Rectangle) {
        for j in rect.y1..=rect.y2 {
            for i in rect.x1..=rect.x2 {
                self.grid[j][i] = 1;
            }
        };
    }

    fn turn_off(&mut self, rect: &Rectangle) {
        for j in rect.y1..=rect.y2 {
            for i in rect.x1..=rect.x2 {
                self.grid[j][i] = 0;
            }
        }
    }

    fn toggle(&mut self, rect: &Rectangle) {
        for j in rect.y1..=rect.y2 {
            for i in rect.x1..=rect.x2 {
                self.grid[j][i] ^= 1;
            }
        }
    }

    fn update(&mut self, inst: &Instruction) {
        match inst.act {
            Action::On => self.turn_on(&inst.rect),
            Action::Off => self.turn_off(&inst.rect),
            Action::Toggle => self.toggle(&inst.rect),
        }
    }
    
    fn turn_on_v2(&mut self, rect: &Rectangle) {
        for j in rect.y1..=rect.y2 {
            for i in rect.x1..=rect.x2 {
                self.grid[j][i] += 1;
            }
        };
    }
    
    fn turn_off_v2(&mut self, rect: &Rectangle) {
        for j in rect.y1..=rect.y2 {
            for i in rect.x1..=rect.x2 {
                self.grid[j][i] = self.grid[j][i].saturating_sub(1);
            }
        }
    }
    
    fn toggle_v2(&mut self, rect: &Rectangle) {
        for j in rect.y1..=rect.y2 {
            for i in rect.x1..=rect.x2 {
                self.grid[j][i] += 2;
            }
        }
    }
    
    fn update_v2(&mut self, inst: &Instruction) {
        match inst.act {
            Action::On => self.turn_on_v2(&inst.rect),
            Action::Off => self.turn_off_v2(&inst.rect),
            Action::Toggle => self.toggle_v2(&inst.rect),
        }
    }
}

fn parse_coords(s: &str) -> [usize; 2] {
    let mut it = s.split(',').map(|d| d.parse().unwrap());
    [it.next().unwrap(), it.next().unwrap()]
}


fn parse_instruction(line: &str) -> Instruction {
    let mut parts = line.split_whitespace();
    let act = match parts.next().unwrap() {
        "toggle" => Action::Toggle,
        "turn" => match parts.next().unwrap() {
            "on" => Action::On,
            "off" => Action::Off,
            _ => unreachable!(),
        },
        _ => unreachable!(),
    };
    let p1 = parse_coords(parts.next().unwrap());
    parts.next().unwrap(); // through
    let p2 = parse_coords(parts.next().unwrap());
    let rect = Rectangle {
        x1: min(p1[0], p2[0]),
        x2: max(p1[0], p2[0]),
        y1: min(p1[1], p2[1]),
        y2: max(p1[1], p2[1]),
    };
    Instruction { act, rect }
}

pub fn part1(input: impl Read) -> i64 {
    let reader = BufReader::new(input);
    let mut grid = Grid::new();
    for line in reader.lines().flatten() {
        let inst = parse_instruction(&line[..]);
        grid.update(&inst);
    }
    grid.count().into()
}

pub fn part2(input: impl Read) -> i64 {
    let reader = BufReader::new(input);
    let mut grid = Grid::new();
    for line in reader.lines().flatten() {
        let inst = parse_instruction(&line[..]);
        grid.update_v2(&inst);
    }
    grid.sum().into()
}


#[cfg(test)]
mod tests {
    use super::*;

    fn run_part1(input: &str) -> i64 {
        part1(input.as_bytes())
    }

    fn run_part2(input: &str) -> i64 {
        part2(input.as_bytes())
    }

    #[test]
    fn parse_instruction_toggle() {
        let inst = parse_instruction("toggle 0,0 through 999,999");
        matches!(inst.act, Action::Toggle);
        assert_eq!(inst.rect.x1, 0);
        assert_eq!(inst.rect.y1, 0);
        assert_eq!(inst.rect.x2, 999);
        assert_eq!(inst.rect.y2, 999);
    }

    #[test]
    fn parse_instruction_turn_on() {
        let inst = parse_instruction("turn on 10,20 through 30,40");
        matches!(inst.act, Action::On);
        assert_eq!(inst.rect.x1, 10);
        assert_eq!(inst.rect.y1, 20);
        assert_eq!(inst.rect.x2, 30);
        assert_eq!(inst.rect.y2, 40);
    }

    #[test]
    fn rectangle_coords_are_normalized() {
        let inst = parse_instruction("turn off 30,40 through 10,20");
        assert_eq!(inst.rect.x1, 10);
        assert_eq!(inst.rect.y1, 20);
        assert_eq!(inst.rect.x2, 30);
        assert_eq!(inst.rect.y2, 40);
    }

    #[test]
    fn part1_single_light_on() {
        let input = "turn on 0,0 through 0,0\n";
        assert_eq!(run_part1(input), 1);
    }

    #[test]
    fn part1_toggle_twice() {
        let input = "\
turn on 0,0 through 0,0
toggle 0,0 through 0,0
toggle 0,0 through 0,0
";
        assert_eq!(run_part1(input), 1);
    }

    #[test]
    fn part1_full_grid_on() {
        let input = "turn on 0,0 through 999,999\n";
        assert_eq!(run_part1(input), 1_000_000);
    }

    #[test]
    fn part1_full_grid_toggle() {
        let input = "\
turn on 0,0 through 999,999
toggle 0,0 through 999,999
";
        assert_eq!(run_part1(input), 0);
    }

    #[test]
    fn part1_overlapping_rectangles() {
        let input = "\
turn on 0,0 through 9,9
turn off 5,5 through 9,9
";
        assert_eq!(run_part1(input), 75);
    }

    #[test]
    fn part2_single_light_brightness() {
        let input = "turn on 0,0 through 0,0\n";
        assert_eq!(run_part2(input), 1);
    }

    #[test]
    fn part2_toggle_increases_by_two() {
        let input = "toggle 0,0 through 0,0\n";
        assert_eq!(run_part2(input), 2);
    }

    #[test]
    fn part2_turn_off_never_negative() {
        let input = "\
turn off 0,0 through 0,0
turn off 0,0 through 0,0
";
        assert_eq!(run_part2(input), 0);
    }

    #[test]
    fn part2_mixed_operations() {
        let input = "\
turn on 0,0 through 0,0
toggle 0,0 through 999,999
";
        assert_eq!(run_part2(input), 2_000_001);
    }

    #[test]
    fn part2_large_rectangle() {
        let input = "turn on 0,0 through 999,999\n";
        assert_eq!(run_part2(input), 1_000_000);
    }
}
