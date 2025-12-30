// use std::{cmp::{max, min}, fmt::Display, io::{BufRead, BufReader, Read}, num::ParseIntError, str::FromStr};

// use tracing::{debug, instrument, trace};


// const SECONDS: u32 = 2503;

// #[derive(Debug)]
// enum ReindeerState {
//     Flight(u32),
//     Rest(u32),
// }

// impl Display for ReindeerState {
//     fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
//         match self {
//             ReindeerState::Flight(secs) => write!(f, "Flight({})", secs),
//             ReindeerState::Rest(secs) => write!(f, "Rest({})", secs),
//         }
//     }
// }

// #[derive(Debug)]
// struct Reindeer {
//     speed: u32,
//     flight_time: u32,
//     rest_time: u32,
//     location: u32,
//     score: u32,
//     state: ReindeerState,
// }

// impl Reindeer {
//     fn new(speed: u32, flight_time: u32, rest_time: u32 ) -> Reindeer {
//         Self{ speed, flight_time, rest_time, location: 0, score: 0, state: ReindeerState::Flight(flight_time) }
//     }

//     #[instrument]
//     fn calc_dist(&self, n: u32) -> i64 {
//         let cycle_time = self.flight_time + self.rest_time;
//         let cycles = n / cycle_time;
//         let remainder = n % cycle_time;
//         let dist = cycles * self.speed * self.flight_time + self.speed * min(remainder, self.flight_time);
//         debug!(dist);
//         dist.into()
//     }

//     fn advance(&mut self) {
//         match self.state {
//             ReindeerState::Flight(secs) => {
//                 self.location += self.speed;
//                 if secs == 1 {
//                     self.state = ReindeerState::Rest(self.rest_time);
//                 } else {
//                     self.state = ReindeerState::Flight(secs - 1);
//                 }
//             }
//             ReindeerState::Rest(secs) => {
//                 if secs == 1 {
//                     self.state = ReindeerState::Flight(self.flight_time);
//                 } else {
//                     self.state = ReindeerState::Rest(secs - 1);
//                 }
//             }
//         }
//     }

// }

// impl FromStr for Reindeer {
//     type Err = ParseIntError;
//     fn from_str(s: &str) -> Result<Self, Self::Err> {
//         // Vixen can fly 8 km/s for 10 seconds, but then must rest for 53 seconds.
//         let mut parts = s.split_ascii_whitespace();
//         let _name = parts.next().unwrap().to_string(); // Vixen
//         for _ in 0..2 { parts.next().unwrap(); }; // can fly
//         let speed = parts.next().unwrap().parse()?; // 8
//         for _ in 0..2 { parts.next().unwrap(); }; // km/s for
//         let flight_time = parts.next().unwrap().parse()?; // 10
//         for _ in 0..6 { parts.next().unwrap(); }; // seconds, but then must rest for
//         let rest_time = parts.next().unwrap().parse()?; // 53
//         Ok(
//             Reindeer::new(speed, flight_time, rest_time)
//         )
//     }
// }

// impl Display for Reindeer {
//     fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
//         write!(f, "{} {} {}", self.location, self.score, self.state)
//     }
// }

// pub fn part1(input: impl Read) -> i64 {
//     let reader = BufReader::new(input);
//     let mut max_dist = 0;
//     for line in reader.lines().flatten() {
//         let reindeer = Reindeer::from_str(&line).unwrap();
//         max_dist = max(max_dist, reindeer.calc_dist(SECONDS))
//     }
//     max_dist
// }

// pub fn part2(input: impl Read) -> i64 {
//     let mut reindeers = Vec::new();
//     let reader = BufReader::new(input);
//     for line in reader.lines().flatten() {
//         reindeers.push(Reindeer::from_str(&line).unwrap());
//     }
//     for _ in 0..SECONDS {
//         for r in &mut reindeers {
//             r.advance();
//         }
//         let max_loc = reindeers.iter().map(|r| r.location).max().unwrap();
//         for r in &mut reindeers {
//             if r.location == max_loc {
//                 r.score += 1;
//             }
//         }
//     }
//     reindeers.iter().map(|r| r.score).max().unwrap() as i64
// }


use std::cmp::max;
use std::io::{BufRead, BufReader, Read};
use std::num::ParseIntError;
use std::str::FromStr;

use tracing::{debug, error, info, trace, warn};

const SECONDS: u32 = 2503;

#[derive(Debug, Clone)]
struct Reindeer {
    speed: u32,
    flight_time: u32,
    rest_time: u32,
}

impl Reindeer {
    fn distance_after(&self, seconds: u32) -> u32 {
        let cycle = self.flight_time + self.rest_time;
        let full_cycles = seconds / cycle;
        let remainder = seconds % cycle;

        let flying_seconds =
            full_cycles * self.flight_time + remainder.min(self.flight_time);

        let distance = flying_seconds * self.speed;

        debug!(
            speed = self.speed,
            flight_time = self.flight_time,
            rest_time = self.rest_time,
            seconds,
            cycle,
            full_cycles,
            remainder,
            flying_seconds,
            distance,
            "Computed distance using analytical model"
        );

        distance
    }
}

impl FromStr for Reindeer {
    type Err = ParseIntError;

    fn from_str(s: &str) -> Result<Self, Self::Err> {
        let parts: Vec<&str> = s.split_ascii_whitespace().collect();

        if parts.len() < 14 {
            error!(line = s, "Malformed input line");
        }

        let speed: u32 = parts[3].parse()?;
        let flight_time: u32 = parts[6].parse()?;
        let rest_time: u32 = parts[13].parse()?;

        debug!(
            speed,
            flight_time,
            rest_time,
            "Parsed reindeer configuration"
        );

        Ok(Reindeer {
            speed,
            flight_time,
            rest_time,
        })
    }
}

#[derive(Debug)]
struct Runner<'a> {
    reindeer: &'a Reindeer,
    distance: u32,
    score: u32,
    flying: bool,
    timer: u32,
}

impl<'a> Runner<'a> {
    fn new(reindeer: &'a Reindeer) -> Self {
        debug!(
            speed = reindeer.speed,
            flight_time = reindeer.flight_time,
            rest_time = reindeer.rest_time,
            "Initializing runner state"
        );

        Self {
            reindeer,
            distance: 0,
            score: 0,
            flying: true,
            timer: reindeer.flight_time,
        }
    }

    fn tick(&mut self, second: u32) {
        trace!(
            second,
            distance = self.distance,
            score = self.score,
            flying = self.flying,
            timer = self.timer,
            "Tick start"
        );

        if self.flying {
            self.distance += self.reindeer.speed;

            trace!(
                second,
                delta = self.reindeer.speed,
                new_distance = self.distance,
                "Applied flight movement"
            );
        }

        if self.timer == 0 {
            warn!(
                second,
                "Timer reached zero before decrement — state machine invariant violated"
            );
        }

        self.timer -= 1;

        if self.timer == 0 {
            self.flying = !self.flying;
            self.timer = if self.flying {
                self.reindeer.flight_time
            } else {
                self.reindeer.rest_time
            };

            debug!(
                second,
                new_state = if self.flying { "Flight" } else { "Rest" },
                reset_timer = self.timer,
                "State transition"
            );
        }

        trace!(
            second,
            distance = self.distance,
            score = self.score,
            flying = self.flying,
            timer = self.timer,
            "Tick end"
        );
    }
}

pub fn part1(input: impl Read) -> i64 {
    info!("Starting Part 1: analytical distance calculation");

    let reader = BufReader::new(input);
    let mut best = 0;
    let mut count = 0;

    for line in reader.lines().flatten() {
        count += 1;
        let reindeer = Reindeer::from_str(&line).unwrap();
        let dist = reindeer.distance_after(SECONDS);

        debug!(
            index = count,
            distance = dist,
            "Evaluated reindeer"
        );

        best = max(best, dist);
    }

    info!(
        reindeer_count = count,
        best_distance = best,
        "Part 1 complete"
    );

    best as i64
}

pub fn part2(input: impl Read) -> i64 {
    info!("Starting Part 2: per-second simulation with scoring");

    let reader = BufReader::new(input);
    let reindeers: Vec<Reindeer> = reader
        .lines()
        .flatten()
        .map(|l| Reindeer::from_str(&l).unwrap())
        .collect();

    if reindeers.is_empty() {
        error!("No reindeer parsed from input");
    }

    info!(
        reindeer_count = reindeers.len(),
        simulation_seconds = SECONDS,
        "Initialized simulation"
    );

    let mut runners: Vec<Runner<'_>> =
        reindeers.iter().map(Runner::new).collect();

    for second in 1..=SECONDS {
        trace!(second, "Simulation second start");

        for runner in &mut runners {
            runner.tick(second);
        }

        let lead_distance = runners
            .iter()
            .map(|r| r.distance)
            .max()
            .unwrap();

        debug!(
            second,
            lead_distance,
            "Computed lead distance"
        );

        let mut leaders = 0;

        for runner in &mut runners {
            if runner.distance == lead_distance {
                runner.score += 1;
                leaders += 1;

                trace!(
                    second,
                    distance = runner.distance,
                    new_score = runner.score,
                    "Awarded point"
                );
            }
        }

        if leaders == 0 {
            warn!(second, "No leaders found for this second");
        }

        trace!(
            second,
            leaders,
            "Simulation second end"
        );
    }

    let best_score = runners
        .iter()
        .map(|r| r.score)
        .max()
        .unwrap();

    info!(
        best_score,
        "Part 2 complete"
    );

    best_score as i64
}


#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Cursor;

    const EXAMPLE: &str = "Comet can fly 14 km/s for 10 seconds, but then must rest for 127 seconds.
Dancer can fly 16 km/s for 11 seconds, but then must rest for 162 seconds.
";

    #[test]
    fn test_reindeer_parse() {
        let r = Reindeer::from_str("Comet can fly 14 km/s for 10 seconds, but then must rest for 127 seconds.").unwrap();
        assert_eq!(r.speed, 14);
        assert_eq!(r.flight_time, 10);
        assert_eq!(r.rest_time, 127);
    }

    #[test]
    fn test_distance_calculation() {
        let r = Reindeer { speed: 14, flight_time: 10, rest_time: 127 };
        assert_eq!(r.distance_after(1000), 1120);

        let r = Reindeer { speed: 16, flight_time: 11, rest_time: 162 };
        assert_eq!(r.distance_after(1000), 1056);
    }
}

