use criterion::{black_box, criterion_group, criterion_main, Criterion};
use aoc2025::three::{
    joltage_from_bank,
    joltage_from_bank_v2,
};

fn bench_joltage_from_bank(c: &mut Criterion) {
    c.bench_function("joltage_from_bank()", |b| {
        b.iter(|| joltage_from_bank(black_box("123482736482871234872329")));
    });
}

fn bench_joltage_from_bank_v2(c: &mut Criterion) {
    c.bench_function("joltage_from_bank()", |b| {
        b.iter(|| joltage_from_bank_v2(black_box("123482736482871234872329"), 2));
    });
}

criterion_group!(benches, bench_joltage_from_bank, bench_joltage_from_bank_v2);
criterion_main!(benches);
