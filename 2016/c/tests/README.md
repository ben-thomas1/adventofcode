# 2016 C tests

From `2016/c`, run `make test` to build the runner and test modules and execute the suite. The solvers require Clang with C23 support and a `bstd` installation discoverable through `pkgconf`.

Day 1's four cases live in [src/days/day1.c](src/days/day1.c). For example, the part 1 case for `R2, L3` passes that text to the solver and checks that it returns `5`. Add cases inside the module's `RUN_TESTS` block using `TEST_BEGIN`, an assertion, and `TEST_END`. The Makefile picks up new day modules under `tests/src/days/`.

Run `make test-clean` to remove test build artifacts. On a system with Valgrind, `make test-memcheck` runs the suite under Valgrind.
