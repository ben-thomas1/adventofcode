#!/usr/bin/env python3

import sys
import time
from collections.abc import Callable
from typing import Any

import typer

from . import (
    one, two, three, four,
    five, six, seven, eight,
    nine, ten, eleven, twelve,
)

app = typer.Typer()


def run_part(
    name: int,
    part: int,
    handlers: dict[int, Callable[[], Any]],
    show_time: bool,
):
    try:
        fn = handlers[part]
    except KeyError:
        raise ValueError("Invalid part")

    if not show_time:
        return fn()

    start = time.perf_counter()
    result = fn()
    elapsed = time.perf_counter() - start
    print(f"{name:2d}-{part} - {elapsed:.3f}s: {result:_}")


def standard_parts(module: Any) -> dict[int, Callable[[], Any]]:
    return {
        1: lambda: module.part1(sys.stdin),
        2: lambda: module.part2(sys.stdin),
    }


@app.command("one")
def cli_one(
    part: int,
    time: bool = typer.Option(False, "--time/--no-time"),
) -> None:
    run_part(1, part, standard_parts(one), time)


@app.command("two")
def cli_two(
    part: int,
    time: bool = typer.Option(False, "--time/--no-time"),
) -> None:
    run_part(2, part, standard_parts(two), time)


@app.command("three")
def cli_three(
    part: int,
    time: bool = typer.Option(False, "--time/--no-time"),
) -> None:
    run_part(3, part, standard_parts(three), time)


@app.command("four")
def cli_four(
    part: int,
    time: bool = typer.Option(False, "--time/--no-time"),
) -> None:
    run_part(4, part, standard_parts(four), time)


@app.command("five")
def cli_five(
    part: int,
    time: bool = typer.Option(False, "--time/--no-time"),
) -> None:
    run_part(5, part, standard_parts(five), time)


@app.command("six")
def cli_six(
    part: int,
    time: bool = typer.Option(False, "--time/--no-time"),
) -> None:
    run_part(6, part, standard_parts(six), time)


@app.command("seven")
def cli_seven(
    part: int,
    time: bool = typer.Option(False, "--time/--no-time"),
) -> None:
    run_part(7, part, standard_parts(seven), time)


@app.command("eight")
def cli_eight(
    part: int,
    time: bool = typer.Option(False, "--time/--no-time"),
) -> None:
    run_part(8, part, standard_parts(eight), time)


@app.command("nine")
def cli_nine(
    part: int,
    time: bool = typer.Option(False, "--time/--no-time"),
) -> None:
    run_part(9, part, standard_parts(nine), time)


@app.command("ten")
def cli_ten(
    part: int,
    time: bool = typer.Option(False, "--time/--no-time"),
) -> None:
    run_part(10, part, standard_parts(ten), time)


@app.command("eleven")
def cli_eleven(
    part: int,
    time: bool = typer.Option(False, "--time/--no-time"),
) -> None:
    handlers = {
        **standard_parts(eleven),
        3: lambda: eleven.draw(sys.stdin),
    }
    run_part(11, part, handlers, time)


@app.command("twelve")
def cli_twelve(
    part: int,
    time: bool = typer.Option(False, "--time/--no-time"),
) -> None:
    run_part(12, part, standard_parts(twelve), time)


if __name__ == "__main__":
    app()
