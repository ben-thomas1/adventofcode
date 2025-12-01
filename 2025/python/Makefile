LOGURU_LEVEL ?= INFO
export LOGURU_LEVEL



test:
	uv run pytest --cov --cov-report=term-missing

clean:
	rm -rf .pytest_cache .ruff_cache .venv .coverage
	fd -HI __pycache__ -X rm -rf {}

all: one two three four five six seven eight nine ten eleven twelve

one:
	@< ./data/1.txt aoc one 1 --time
	@< ./data/1.txt aoc one 2 --time

two:
	@< ./data/2.txt aoc two 1 --time
	@< ./data/2.txt aoc two 2 --time

three:
	@< ./data/3.txt aoc three 1 --time
	@< ./data/3.txt aoc three 2 --time

four:
	@< ./data/4.txt aoc four 1 --time
	@< ./data/4.txt aoc four 2 --time

five:
	@< ./data/5.txt aoc five 1 --time
	@< ./data/5.txt aoc five 2 --time

six:
	@< ./data/6.txt aoc six 1 --time
	@< ./data/6.txt aoc six 2 --time

seven:
	@< ./data/7.txt aoc seven 1 --time
	@< ./data/7.txt aoc seven 2 --time

eight:
	@< ./data/8.txt aoc eight 1 --time
	@< ./data/8.txt aoc eight 2 --time

nine:
	@< ./data/9.txt aoc nine 1 --time
	@< ./data/9.txt aoc nine 2 --time

ten:
	@< ./data/10.txt aoc ten 1 --time
	@< ./data/10.txt aoc ten 2 --time

eleven:
	@< ./data/11.txt aoc eleven 1 --time
	@< ./data/11.txt aoc eleven 2 --time

twelve:
	@< ./data/12.txt aoc twelve 1 --time
	@< ./data/12.txt aoc twelve 2 --time













