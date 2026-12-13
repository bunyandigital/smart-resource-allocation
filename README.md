# Smart Resource Allocation & Optimization

**Algorithm Design & Analysis — Practical Exam** · C++17 · no external dependencies.

Sort an inventory by price and by expected profit, find ranked products fast, and pick the most
profitable combination under a capacity limit — the classic **0/1 knapsack** — with everything
deterministic and reproducible (fixed seeds).

## What's inside

| Task | What it does | File |
|---|---|---|
| 1 | **Merge Sort** vs **Randomized QuickSort**, timed at 100 / 1k / 10k / 100k, auto-verified to give the same order | `src/sorting.cpp` |
| 2 | **Quickselect** → k-th cheapest, median price, k-th most profitable (each checked against a full sort) | `src/selection.cpp` |
| 3 | Divide & conquer, recurrence `T(n)=2T(n/2)+Θ(n)`, Master Theorem, theory vs experiment | `REPORT.md` §3 |
| 4 | **0/1 knapsack by DP** over integer units (exact), full solution reconstruction, compared to greedy | `src/knapsack.cpp` |
| 5 | Report: comparisons, discussion, limitations, improvements | `REPORT.md` |

📄 **[REPORT.md](REPORT.md)** — the full written report (the main deliverable).
🎤 **[PRESENTATION.md](PRESENTATION.md)** — a 5-minute defence script, slide by slide.

## Layout

```
include/                   headers (product, sorting, selection, knapsack, main)
src/                       implementation + experiment driver
tests/test_main.cpp        unit-test suite (all passing)
.github/workflows/ci.yml   CI: build + test + run on every push
REPORT.md                  the final technical report
PRESENTATION.md            how to present it
results.txt                sample output of a full run
```

## Build & run

```bash
cmake -S . -B build && cmake --build build
./build/main     # runs every experiment (output -> results.txt)
./build/tests    # runs the unit tests  -> ALL TESTS PASSED
```

No CMake? One line each:

```bash
g++ -std=c++17 -O2 -Iinclude -o build/main src/main.cpp src/main_entry.cpp \
    src/product.cpp src/sorting.cpp src/selection.cpp src/knapsack.cpp
g++ -std=c++17 -O2 -Iinclude -o build/tests tests/test_main.cpp \
    src/product.cpp src/sorting.cpp src/selection.cpp src/knapsack.cpp
```

## What the tests cover

merge/quick agreement · k-th cheapest at both ends · median (even and odd n) · k-th most profitable ·
knapsack DP vs **exhaustive brute force** · capacity respected · budget respected · reported profit
matches the selection · greedy is never better than DP.
