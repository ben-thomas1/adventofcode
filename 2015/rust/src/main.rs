use std::fs::File;
use std::io::{self, Read};

use clap::{Parser, Subcommand, ValueEnum};
use tracing::info;
use tracing_subscriber::EnvFilter;

use aoc2015::*;

#[derive(Parser, Debug)]
#[command(name = "aoc2015", version)]
struct Cli {
    #[command(subcommand)]
    command: DayCommand,
}

#[derive(Subcommand, Debug)]
enum DayCommand {
    Day1(DayArgs),  Day2(DayArgs),  Day3(DayArgs),  Day4(DayArgs),  Day5(DayArgs),
    Day6(DayArgs),  Day7(DayArgs),  Day8(DayArgs),  Day9(DayArgs),  Day10(DayArgs),
    Day11(DayArgs), Day12(DayArgs), Day13(DayArgs), Day14(DayArgs), Day15(DayArgs),
    Day16(DayArgs), Day17(DayArgs), Day18(DayArgs), Day19(DayArgs), Day20(DayArgs),
    Day21(DayArgs), Day22(DayArgs), Day23(DayArgs), Day24(DayArgs), Day25(DayArgs),
}

#[derive(Parser, Debug)]
struct DayArgs {
    #[arg(value_enum)]
    part: Part,

    #[arg(value_name = "INPUT")]
    input: Option<String>,
}

#[derive(Clone, ValueEnum, Debug)]
enum Part {
    #[value(name = "1")]
    One,
    #[value(name = "2")]
    Two,
}

fn main() -> io::Result<()> {
    init_tracing();

    let cli = Cli::parse();
    info!("Running aoc2015: {:?}", cli.command);

    match cli.command {
        DayCommand::Day1(args)  => run(args,  day1::part1,  day1::part2)?,
        DayCommand::Day2(args)  => run(args,  day2::part1,  day2::part2)?,
        DayCommand::Day3(args)  => run(args,  day3::part1,  day3::part2)?,
        DayCommand::Day4(args)  => run(args,  day4::part1,  day4::part2)?,
        DayCommand::Day5(args)  => run(args,  day5::part1,  day5::part2)?,
        DayCommand::Day6(args)  => run(args,  day6::part1,  day6::part2)?,
        DayCommand::Day7(args)  => run(args,  day7::part1,  day7::part2)?,
        DayCommand::Day8(args)  => run(args,  day8::part1,  day8::part2)?,
        DayCommand::Day9(args)  => run(args,  day9::part1,  day9::part2)?,
        DayCommand::Day10(args) => run(args, day10::part1, day10::part2)?,
        DayCommand::Day11(args) => run(args, day11::part1, day11::part2)?,
        DayCommand::Day12(args) => run(args, day12::part1, day12::part2)?,
        DayCommand::Day13(args) => run(args, day13::part1, day13::part2)?,
        DayCommand::Day14(args) => run(args, day14::part1, day14::part2)?,
        DayCommand::Day15(args) => run(args, day15::part1, day15::part2)?,
        DayCommand::Day16(args) => run(args, day16::part1, day16::part2)?,
        DayCommand::Day17(args) => run(args, day17::part1, day17::part2)?,
        DayCommand::Day18(args) => run(args, day18::part1, day18::part2)?,
        DayCommand::Day19(args) => run(args, day19::part1, day19::part2)?,
        DayCommand::Day20(args) => run(args, day20::part1, day20::part2)?,
        DayCommand::Day21(args) => run(args, day21::part1, day21::part2)?,
        DayCommand::Day22(args) => run(args, day22::part1, day22::part2)?,
        DayCommand::Day23(args) => run(args, day23::part1, day23::part2)?,
        DayCommand::Day24(args) => run(args, day24::part1, day24::part2)?,
        DayCommand::Day25(args) => run(args, day25::part1, day25::part2)?,
    }
    Ok(())
}


fn run(
    args: DayArgs,
    part1: fn(Box<dyn Read>) -> i64,
    part2: fn(Box<dyn Read>) -> i64,
) -> io::Result<()> {
    let input: Box<dyn Read> = match args.input {
        Some(path) => Box::new(File::open(path)?),
        None => Box::new(io::stdin()),
    };

    let result = match args.part {
        Part::One => part1(input),
        Part::Two => part2(input),
    };

    println!("{result}");
    Ok(())
}

fn init_tracing() {
    let filter = EnvFilter::try_from_default_env()
        .unwrap_or_else(|_| EnvFilter::new("info"));

    tracing_subscriber::fmt()
        .with_env_filter(filter)
        .with_target(false)
        .init();
}

