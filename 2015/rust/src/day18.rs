use std::io::{BufRead, BufReader, Read};
use std::{env, mem};
use std::thread::sleep;
use std::time::Duration;

use tracing::{debug, trace};

#[derive(Clone, Debug, PartialEq)]
enum LightState {
    On,
    Off,
}

struct Grid {
    curr: Vec<Vec<LightState>>,
    next: Vec<Vec<LightState>>,
}

impl Grid {
    fn parse_line(line: String) -> Vec<LightState> {
        let mut row = Vec::new();
        for c in line.chars() {
            let tile = match c {
                '.' => LightState::Off,
                '#' => LightState::On,
                _ => unreachable!("Input must always contain only '.' or '#'"),
            };
            row.push(tile);
        }
        row
    }

    fn from_impl_read(input: impl Read) -> Self {
        let reader = BufReader::new(input);
        let mut curr = Vec::new();
        for line in reader.lines().flatten() {
            curr.push(Grid::parse_line(line));
        }
        let next = vec![vec![LightState::Off; curr[0].len()]; curr.len()];
        Grid { curr, next }
    }

    fn set_corners_on(&mut self) {
        for j in [0, self.curr.len()-1] {
            for i in [0, self.curr[0].len()-1] {
                self.curr[j][i] = LightState::On;
            }
        }
    }

    fn render(&self) {
        let mut s = String::new();
        s.push('\n');
        for row in &self.curr {
            for tile in row {
                match tile {
                    LightState::On => s.push('#'),
                    LightState::Off => s.push('.'),
                }
            }
            s.push('\n');
        }
        trace!("{}", s);
    }

    fn count_lights_on(&self) -> u32 {
        let mut count = 0;
        for row in &self.curr {
            for tile in row {
                match tile {
                    LightState::On => count += 1,
                    LightState::Off => {},
                };
            }
        }
        count
    }

    fn count_neighbours(&self, idx_y: usize, idx_x: usize) -> u32 {
        let mut count = 0;
        
        for dy in -1..=1 {
            for dx in -1..=1 {
                if dx == 0 && dy == 0 {
                    continue;
                }

                let target_y = idx_y as i32 + dy;
                let target_x = idx_x as i32 + dx;

                if target_y >= 0 && (target_y as usize) < self.curr.len() &&
                   target_x >= 0 && (target_x as usize) < self.curr[0].len() &&
                   self.curr[target_y as usize][target_x as usize] == LightState::On {
                        count += 1;
                }
            }
        }
        count
    }

    fn update_tile(tile_state: LightState, n_nei: u32) -> LightState {
        match tile_state {
            LightState::On => {
                if n_nei == 2 || n_nei == 3 {
                    LightState::On
                } else {
                    LightState::Off
                }
            },
            LightState::Off => {
                if n_nei == 3 {
                    LightState::On
                } else {
                    LightState::Off
                }
            },
        }
    }

    fn update(&mut self) {
        for j in 0..self.curr.len() {
            for i in 0..self.curr[0].len() {
                let tile_state = self.curr[j][i].clone();
                let n_nei = self.count_neighbours(j, i);
                self.next[j][i] = Grid::update_tile(tile_state, n_nei);
            }
        }
        mem::swap(&mut self.curr, &mut self.next);
    }

    
}

pub fn part1(input: impl Read) -> i64 {
    let mut grid = Grid::from_impl_read(input);
    grid.render();
    for i in 0..100 {
        grid.update();
        debug!("{}: Lights on: {}", i, grid.count_lights_on());
        grid.render();
        if let Ok(log_level) = env::var("RUST_LOG") && log_level.to_lowercase() == "trace" {
            sleep(Duration::from_millis(100));
        }
    };
    grid.count_lights_on() as i64
}

pub fn part2(input: impl Read) -> i64 {
    let mut grid = Grid::from_impl_read(input);
    grid.set_corners_on();
    grid.render();
    for i in 0..100 {
        grid.update();
        grid.set_corners_on();
        if let Ok(log_level) = env::var("RUST_LOG") && log_level.to_lowercase() == "trace" {
            sleep(Duration::from_millis(100));
        }
        debug!("{}: Lights on: {}", i, grid.count_lights_on());
        grid.render();
    };
    grid.count_lights_on() as i64
}


#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    const EXAMPLE: &str = ".#.#.#
...##.
#....#
..#...
#.#..#
####..
";

    #[test]
    fn test_parse_grid() {
        let grid = Grid::from_impl_read(Cursor::new(EXAMPLE.as_bytes()));
        assert_eq!(grid.curr.len(), 6);
        assert_eq!(grid.curr[0].len(), 6);
    }

    #[test]
    fn test_light_state() {
        let on = LightState::On;
        let off = LightState::Off;
        assert_eq!(on, LightState::On);
        assert_eq!(off, LightState::Off);
        assert_ne!(on, off);
    }
}
