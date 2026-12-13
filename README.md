# Smart Resource Allocation & Optimization

**Algorithm Design & Analysis — Practical Exam** · C++17 · no external dependencies.

Deterministic, reproducible solution to the inventory optimisation problem:
sorting by price and by expected profit, selection of ranked elements, complexity
analysis, and exact 0/1 knapsack optimisation under a capacity and a budget.

## Features

- **Task 1** — Merge Sort and Randomized QuickSort (function-object comparators), timed on
  100 / 1,000 / 10,000 / 100,000 products, with automatic cross-verification that both
  algorithms produce the same key order.
- **Task 2** — Quickselect for the k-th cheapest product, the median price and the k-th most
  profitable product, each verified against a full sort.
- **Task 3** — Divide & conquer analysis, the Merge Sort recurrence `T(n) = 2T(n/2) + Θ(n)`,
  its solution by the Master Theorem, the expected complexity of Randomized QuickSort, and a
  theory-vs-experiment comparison.
- **Task 4** — 0/1 knapsack solved by dynamic programming over integer weight/price units
  (exact, no floating-point drift) with full solution reconstruction, compared against a
  greedy density heuristic.
- **Task 5** — fully commented source, unit tests, and a written report.

## Layout

```
include/      headers (product, sorting, selection, knapsack, main)
src/          implementation + experiment driver
tests/        unit-test suite
REPORT.md     written analysis: recurrences, complexity, experimental discussion
results.txt   sample output of a full run
```

## Build & run

```bash
cmake -S . -B build && cmake --build build
./build/main     # experiments -> results.txt
./build/tests    # unit tests
```

Or without CMake:

```bash
g++ -std=c++17 -O2 -Iinclude -o build/main src/main.cpp src/main_entry.cpp \
    src/product.cpp src/sorting.cpp src/selection.cpp src/knapsack.cpp
g++ -std=c++17 -O2 -Iinclude -o build/tests tests/test_main.cpp \
    src/product.cpp src/sorting.cpp src/selection.cpp src/knapsack.cpp
```

## Test suite

`./build/tests` covers: merge/quick agreement, k-th-cheapest at both ends, median,
k-th-most-profitable, knapsack DP vs exhaustive brute force, capacity and budget
respect, profit consistency, and greedy-is-never-better-than-DP. All tests pass.
