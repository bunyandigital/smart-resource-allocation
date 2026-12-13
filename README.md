# Smart Resource Allocation & Optimization

**Algorithm Design & Analysis — Practical Exam**

A C++17 solution for managing and optimizing a large product inventory. Every product has a **Product ID, Price, Weight, Priority and Expected Profit**, and the program analyses the inventory, sorts it by different criteria, identifies specific products efficiently, and selects the most profitable combination subject to a budget and a carrying capacity.

## Tasks implemented

| Task | What it does | Files |
|---|---|---|
| **1. Sorting** | Merge Sort and Randomized QuickSort, by price and by expected profit, with execution-time comparison for n = 100 / 1,000 / 10,000 / 100,000 | `src/sorting.cpp` |
| **2. Selection** | Quickselect for the k-th cheapest product, the median price, and the k-th most profitable product | `src/selection.cpp` |
| **3. Complexity analysis** | Divide & conquer analysis, recurrence relations and their solutions, theory vs. experiments | `REPORT.md` |
| **4. 0/1 Knapsack** | Exact dynamic programming (two constraints: capacity *and* budget) compared against a greedy ratio heuristic | `src/knapsack.cpp` |
| **5. Documentation & verification** | This README, `REPORT.md`, and an automated unit-test suite | `tests/test_main.cpp` |

## Project layout

```
include/            product.hpp  sorting.hpp  selection.hpp  knapsack.hpp
src/                product.cpp   sorting.cpp   selection.cpp   knapsack.cpp
                    main.cpp      main_entry.cpp
tests/              test_main.cpp
CMakeLists.txt      build definition (core library + main + tests, CTest enabled)
REPORT.md           complexity analysis & experimental discussion
```

## Build & run

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

./build/main          # runs every task and prints the timing/verification report
./build/tests         # runs the unit-test suite
ctest --test-dir build --output-on-failure
```

Without CMake:

```bash
g++ -std=c++17 -O2 -Iinclude -o main src/main.cpp src/main_entry.cpp src/product.cpp src/sorting.cpp src/selection.cpp src/knapsack.cpp
g++ -std=c++17 -O2 -Iinclude -o tests tests/test_main.cpp src/product.cpp src/sorting.cpp src/selection.cpp src/knapsack.cpp
```

## Complexity summary

| Algorithm | Time | Space | Note |
|---|---|---|---|
| Merge Sort | Θ(n log n) guaranteed | Θ(n) buffer | stable |
| Randomized QuickSort | Θ(n log n) expected, Θ(n²) worst | O(log n) stack | in-place, not stable |
| Quickselect | Θ(n) expected | O(1) extra | only one element needed |
| Knapsack DP | Θ(n · W · B) | Θ(n · W · B) | exact optimum |
| Knapsack Greedy | Θ(n log n) | O(n) | heuristic, not optimal |

## Highlights from the experiments

- Both sorting algorithms scale as Θ(n log n); Merge Sort is consistently faster at large n because of its guaranteed bound and cache-friendly merge.
- Quickselect is **4.5×–17× faster** than a full sort, because it computes one ranked element instead of the whole order.
- The knapsack DP found a solution **3.18× more profitable** than the greedy heuristic (8242.44 vs 2590.72 on the test data) by tracking capacity and budget jointly, while greedy left most of the capacity unused.

## Correctness

The test suite (30+ assertions) checks that both sorting algorithms agree key-by-key, that every selection result matches a full sort (k = 0, k = n-1 and the median, for n = 1 … 1000), that the knapsack DP matches an exhaustive brute-force search, that the reconstructed selection respects the capacity and budget and yields exactly the reported profit, and that greedy never beats the DP. `main.cpp` additionally re-verifies all of this at run time and prints `[both algorithms agree: YES]` for every input size.

Test data is generated with a fixed seed, so every run is reproducible.
