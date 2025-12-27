use std::io::Cursor;
use std::hint::black_box;
use criterion::{criterion_group, criterion_main, Criterion};

use aoc2015::day11::{part1, part2};

fn load_input() -> &'static str {
    include_str!("../../data/11.txt")
}

fn bench_part1(c: &mut Criterion) {
    let input = load_input();
    c.bench_function("11-1", |b| {
        b.iter(|| {
            part1(black_box(Cursor::new(input.as_bytes())))
        })
    });
}

fn bench_part2(c: &mut Criterion) {
    let input = load_input();
    c.bench_function("11-2", |b| {
        b.iter(|| {
            part2(black_box(Cursor::new(input.as_bytes())))
        })
    });
}

criterion_group!(benches, bench_part1, bench_part2);
criterion_main!(benches);

