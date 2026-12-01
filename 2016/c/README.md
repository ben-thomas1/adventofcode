

 

```
aoc2016/
├── Makefile
├── include/
│   ├── aoc.h
│   ├── days.h
│   └── util/
│       ├── file.h
│       ├── parse.h
│       └── vector.h
├── src/
│   ├── main.c
│   ├── days/
│   │   ├── day01.c
│   │   ├── day02.c
│   │   ├── day03.c
│   │   └── ...
│   └── util/
│       ├── file.c
│       ├── parse.c
│       └── vector.c
├── data/
│   ├── 1.txt
│   ├── 2.txt
│   └── ...
└── build/
    ├── debug/
    └── release/
```


## Editor setup

From `2016/c`, run `uvx compiledb -n -f make -B debug test` to generate `compile_commands.json` from a Make dry run. Rerun it when sources or compiler flags change. Builds and solver tests use the `bstd` flags reported by `pkgconf`.
