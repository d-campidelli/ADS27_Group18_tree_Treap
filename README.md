# ADS27_Group18_tree_Treap

Repository for the "Algorithmic Heritage Initiative" project, developed by Group 18 for the Algorithms and Data Structures course.

A C++20 implementation of the **treap**, the randomized search tree presented by C. R. Aragon and R. G. Seidel in "Randomized Search Trees" (FOCS 1989). History, pseudocode and analysis are in [REPORT.md](REPORT.md).

## Group members

| Name | Student ID |
|---|---|
| Dante Campidelli | 262990 |
| Silvia Ianni | 260980 |
| Filippo Nassini | 261959 |


## Requirements

- g++ 12 or newer
- CMake 3.20 or newer (optional, see below)
- a Linux environment
- Python 3 with matplotlib, only to redraw the plots (`sudo apt install python3-matplotlib`)

> while it could be built on windows with MinGW, by default the AddressSanitizer (`libasan`) library needed in tests is missing


## Build and run

All commands are run from the repository folder.

### With CMake

```sh
cmake -S . -B build
cmake --build build
```

the binaries are inside /build

```sh
./build/treap_test
./build/treap_bench
```

### or build it with g++ only

```sh
g++ -std=c++20 -O2 -Wall -Wextra -Werror -fsanitize=address -Isrc tests/test.cpp src/treap.cpp -o treap_test
g++ -std=c++20 -O2 -Wall -Wextra -Werror -Isrc bench/bench.cpp src/treap.cpp -o treap_bench
```

### Benchmark and plots in one command

```sh
bash bench/run_bench.sh          # 5 repetitions, n = 2^10 .. 2^20 (about 4 minutes)
bash bench/run_bench.sh 2 16     # quick run: 2 repetitions, n up to 2^16
```

It builds the project, runs the benchmark and redraws the plots, overwriting `results/`.

## Files

| File | Content |
|---|---|
| `src/metrics.hpp` | official course header (not modified) |
| `src/treap.hpp` | `Node` and the `SearchTree` class |
| `src/treap.cpp` | the treap implementation |
| `tests/test.cpp` | correctness tests |
| `bench/bench.cpp` | benchmark: treap vs plain BST vs `std::map` |
| `bench/plot.py` | draws the plots from the benchmark data |
| `bench/run_bench.sh` | builds, runs the benchmark and draws the plots |
| `results/` | benchmark data (`results.csv`), machine description (`environment.txt`) and plots (`*.png`) |
| `CMakeLists.txt` | build configuration |
| `images/` | contains the images for the report |
| `REPORT.md` | the report |


## Expected output

### Tests

`./build/treap_test` prints:

```
136/136 checks passed
ALL TESTS PASSED
```

and returns 0. If a check fails, it prints the name of the test and the line of the failed
check, for example `FAIL [erase] tests/test.cpp:193: t.erase(k, m)`, and returns 1.
The tests are built with AddressSanitizer, so a memory leak or a bad memory access also stops
the program with an error.

### Benchmark

`./build/treap_bench` prints a CSV table on the standard output, one row per structure,
input, size and repetition (about 4 minutes; `./build/treap_bench 1 12` is a quick run):

```
structure,workload,n,rep,insert_ns,find_ns,erase_ns,height,cmp_find,rot_ins,rot_del
treap,random,1024,0,...
```

`bash bench/run_bench.sh` saves this table in `results/results.csv` and draws the plots used
in the report (`results/*.png`). Times change from machine to machine; heights, comparisons
and rotations are the same on every machine, because the seeds are fixed.

## Work division

| Part | Who |
|---|---|
| Historical paper and sources context, reconstruction and pseudocode, REPORT (1, 2, 3, 5, 7) | Dante Campidelli |
| Implementation, metrics, documentation, build and README | Filippo Nassini |
| Tests, benchmark, plots, complexity analysis and experiments, REPORT (4, 5, 6), | Silvia Ianni |
