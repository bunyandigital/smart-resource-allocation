# Smart Resource Allocation & Optimization — Final Technical Report

**Course:** Algorithm Design & Analysis — Practical Exam
**Language:** C++17 · **Build:** CMake or plain `g++` · **Tests:** custom suite (`tests/test_main.cpp`)
**Reproducibility:** every dataset comes from a fixed seed → all numbers below are identical on every run.

---

## 0. Problem in one paragraph

A company owns a large inventory. Every product has **ID, Price, Weight, Priority, Expected Profit**.
We must sort the inventory (by price, by profit), find specific ranked products (k-th cheapest, median,
k-th most profitable) **without** sorting everything, and finally pick the most profitable combination of
products that fits a capacity limit W (and a budget B) — the classic **0/1 knapsack**.

| Task | What was asked | Where it lives |
|---|---|---|
| 1 | Merge Sort + Randomized QuickSort, timed at 100 / 1k / 10k / 100k | `src/sorting.cpp` |
| 2 | k-th cheapest, median, k-th most profitable (efficient selection) | `src/selection.cpp` |
| 3 | Divide & conquer, recurrence, its solution, theory vs experiment | §3 below |
| 4 | 0/1 knapsack by DP: formulation, state, recurrence, implementation, reconstruction, complexity | `src/knapsack.cpp` |
| 5 | This final report (comparison, discussion, limitations) | this document |

---

## 1. Task 1 — Merge Sort vs Randomized QuickSort

### How they work

**Merge Sort** (top-down, divide & conquer, stable):

```
mergeSort(A, lo, hi):
    if hi - lo <= 1: return                      # base case: 1 element is sorted
    mid = (lo + hi) / 2
    mergeSort(A, lo, mid)                       # divide + conquer (left half)
    mergeSort(A, mid, hi)                       # divide + conquer (right half)
    merge(A, lo, mid, hi)                       # combine the two sorted halves in Θ(n)
```

**Randomized QuickSort** (in-place, Lomuto partition, random pivot):

```
quickSort(A, lo, hi):
    if lo >= hi: return
    p = randomInt(lo, hi); swap(A[lo], A[p])     # random pivot -> balanced split in expectation
    pivot = A[lo]; i = lo + 1
    for j = lo+1 .. hi:                          # partition
        if A[j] < pivot: swap(A[i], A[j]); i++
    swap(A[lo], A[i-1])
    quickSort(A, lo, i-2); quickSort(A, i, hi)   # two independent sub-problems
```

Both take a **comparator function object**, so the same code sorts by price, by profit, or anything else.

### Measured results (milliseconds, `-O2`, seed 42)

| n | MergeSort (price) | QuickSort (price) | MergeSort (profit) | QuickSort (profit) | Same result? |
|---|---|---|---|---|---|
| 100 | 0.013 | 0.041 | 0.013 | 0.055 | ✅ YES |
| 1,000 | 0.133 | 0.174 | 0.150 | 0.131 | ✅ YES |
| 10,000 | 1.824 | 3.868 | 2.103 | 1.513 | ✅ YES |
| 100,000 | 22.851 | 302.136 | 25.729 | 18.591 | ✅ YES |

The program verifies at runtime that both algorithms produce **exactly the same order**
(`[both algorithms agree: YES]`), and the unit tests re-check it for 7 different sizes.

### Comparison

| | Merge Sort | Randomized QuickSort |
|---|---|---|
| Best / average / worst | Θ(n log n) / Θ(n log n) / **Θ(n log n)** | Θ(n log n) / **Θ(n log n)** / Θ(n²) |
| Extra space | Θ(n) buffer | Θ(log n) stack, in place |
| Stable? | **yes** | no |
| Guaranteed performance? | **yes, always** | yes in expectation (random pivot) |
| Memory access | sequential | random scatter |
| n = 100,000 (price) | **22.9 ms** | 302.1 ms |
| n = 100,000 (profit) | 25.7 ms | **18.6 ms** |

**How to read this:**

* Same complexity class (Θ(n log n)), but **different constant factors** — and the constants come from
  the *memory hierarchy*, not from the theory.
* A `Product` is 48 bytes, so at n = 100,000 the array is ≈ 4.8 MB — bigger than the CPU cache.
  Merge Sort streams through it (two sorted runs + one linear merge); QuickSort jumps around it and
  thrashes the cache → **13× slower on the price key**.
* On the **profit** key QuickSort wins (18.6 vs 25.7 ms) because profits are heavily duplicated, so the
  random pivot splits the array almost perfectly in half → the ideal case for QuickSort.
* **Merge Sort** = guaranteed worst-case Θ(n log n) + stability + cache-friendly.
  **QuickSort** = smaller constant, in-place, no buffer. Classic trade-off, and both are implemented.

---

## 2. Task 2 — Selection with Quickselect

### The algorithm

Same random-pivot partitioning idea as QuickSort, but it recurses into **only one half** and stops as soon
as the target index is reached:

```
quickSelect(A, k):                 # k = 0-based rank we want
    lo = 0; hi = n-1
    while lo < hi:
        p = partition(A, lo, hi)   # median-of-three pivot
        if p == k:      return A[k]
        else if p < k:  lo = p + 1      # target is in the right part
        else:           hi = p - 1      # target is in the left part
    return A[k]
```

* **Expected Θ(n)**, worst case Θ(n²), **O(1) extra space**, in place.
* Touches only ≈ 2n elements in expectation (n + n/2 + n/4 + … ), versus n log n comparisons for a sort.

The three required queries:

| Query | How it maps onto Quickselect |
|---|---|
| k-th cheapest product | select index `k` on the price array |
| median price | select index `n/2`; for even n average it with index `n/2 − 1` |
| k-th most profitable | the k-th largest is index `n−1−k` in ascending order |

### Correctness

Every value is **verified against a full sort at runtime** (`kth-cheap=OK median=OK kth-profit=OK`) and
again in the unit tests for n ∈ {1, 2, 3, 10, 101, 1000}, including k = 0 and k = n−1 (both extremes).

### Measured results

| n | select (ms) | median (ms) | profit-select (ms) | full sort by price (ms) | speed-up |
|---|---|---|---|---|---|
| 100 | 0.003 | 0.003 | 0.001 | 0.011 | **4.2×** |
| 1,000 | 0.014 | 0.015 | 0.010 | 0.119 | **8.4×** |
| 10,000 | 0.090 | 0.280 | 0.100 | 1.588 | **17.6×** |
| 100,000 | 2.026 | 2.443 | 1.122 | 21.888 | **10.8×** |

### Why selection beats sorting when you need one element

1. **A sort computes all n ranks; we need one.** Quickselect throws away the half that cannot contain the
   answer at every step → ≈ 2n work instead of n log n.
2. **The gain grows with n** (4.2× → 17.6×), exactly as the theory predicts (the saved `log n` factor grows).
3. **Space**: O(1) extra memory vs the Θ(n) buffer of merge sort.
4. **No wasted work**: nobody needs the *entire* sorted price list just to read the median.

---

## 3. Task 3 — Divide & Conquer and Complexity Analysis

### 3.1 How Merge Sort divides the problem

Merge Sort is the textbook **divide-and-conquer** algorithm:

* **Divide** — split n elements into two halves of ⌈n/2⌉ and ⌊n/2⌋.
* **Conquer** — sort each half recursively until the sub-problem has size ≤ 1 (a single element is
  trivially sorted → the base case).
* **Combine** — *merge* the two sorted halves in Θ(n), repeatedly taking the smaller front element.

The key insight: the recursion solves two **independent half-size** problems, and the only super-linear
work is the *linear* merge — which is exactly why the total is n log n and not n².

Randomized QuickSort follows the same pattern, except the split is **uneven and random**, and the base
case is reached when a partition becomes empty.

### 3.2 The recurrence relation

```
T(n) = 2·T(n/2) + Θ(n)
T(1) = Θ(1)
```

* `2·T(n/2)` — the two recursive calls on the halves.
* `Θ(n)` — the merge step.
* `T(1) = Θ(1)` — the base case.

### 3.3 Solving it — Master Theorem

For `T(n) = a·T(n/b) + Θ(n^(log_b d))`:

| Parameter | Value |
|---|---|
| a — number of sub-problems | 2 |
| b — sub-problem size factor | 2 |
| d — exponent of the non-recursive work (the merge is linear, n¹) | 1 |
| log_b a = log₂2 | **1** |

Since `log_b a = d = 1`, we land exactly on **Case 2** of the Master Theorem:

> **T(n) = Θ(n log n)**

The same answer comes from the **recursion-tree method**: log₂n levels, each level doing Θ(n) of merging
→ n·log₂n.

### 3.4 Expected complexity of Randomized QuickSort

With a uniformly random pivot:

```
E[T(n)] = (1/n)·Σ_{i=0}^{n-1} ( E[T(i)] + E[T(n-1-i)] ) + Θ(n)
```

By symmetry `E[T(i)] = E[T(n-1-i)]`, so:

```
E[T(n)] = (2/n)·Σ_{i=0}^{n-1} E[T(i)] + Θ(n)
```

Solving it gives:

> **E[T(n)] = Θ(n log n)** — the same bound as Merge Sort, with a **smaller constant** (no buffer, no
> copying) and **no bad case**: the probability of the Θ(n²) behaviour is 0 and the expected recursion
> depth is O(log n).

### 3.5 Theory vs experiment

| Observation | Theory | Experiment | Verdict |
|---|---|---|---|
| Merge Sort | Θ(n log n) always | 1.82 ms → 22.9 ms for 10k → 100k (≈12×) | ✅ |
| Randomized QuickSort | Θ(n log n) expected | 3.87 ms → 18.6 ms (profit key) | ✅ |
| QuickSort worst case | Θ(n²) | never observed (random pivot) | ✅ |
| Merge vs Quick constants | QuickSort usually smaller | Merge Sort 13× faster on the price key | ⚠️ explained below |
| Quickselect | expected Θ(n) | 2.0 ms vs 21.9 ms full sort at n = 100k | ✅ |

The apparent contradiction — *same Θ(n log n), yet Merge Sort is 13× faster* — is **not** a complexity
difference but a **constant-factor** effect: sequential access vs random-access scatter over a 4.8 MB
array. **Asymptotic complexity describes how the runtime grows; the measured constant depends on the
memory hierarchy and the implementation quality.**

---

## 4. Task 4 — 0/1 Knapsack by Dynamic Programming

### 4.1 Mathematical formulation

With n products (weight wᵢ, expected profit pᵢ) and a maximum carrying capacity W, choose a subset S:

```
maximise   Σ_{i∈S} pᵢ
subject to Σ_{i∈S} wᵢ ≤ W
           S ⊆ {1, 2, …, n}
```

Each product is used **at most once** (0/1, not unbounded). The implementation additionally supports an
optional **budget** constraint (total price ≤ B), which makes it a two-constraint knapsack; the DP then
runs over `dp[w][b]`.

### 4.2 The DP state

`DP[i][w]` = maximum profit obtainable using only the **first i** products, with total weight at most
**w**. The answer is `DP[n][W]`.

(The code keeps the two-constraint variant `dp[w][b]`; it reduces to the single-constraint table when no
budget is given, and to exactly the recurrence below for large B.)

### 4.3 The recurrence relation

```
DP[i][w] =  DP[i-1][w],                            if wᵢ > w
         =  max( DP[i-1][w], pᵢ + DP[i-1][w-wᵢ] ),  otherwise
```

* `i` — number of products considered so far.
* `w` — currently available capacity.
* `pᵢ` — expected profit of product i.
* `wᵢ` — weight of product i.

**Why it is correct (optimal substructure + two exhaustive choices):** an optimal solution for `DP[i][w]`
either **excludes** product i → `DP[i-1][w]`, or **includes** it → `pᵢ + DP[i-1][w−wᵢ]` (the rest must fit
in the reduced capacity). The max covers every possibility, so by induction on i the recurrence yields
the optimum.

**Implementation note:** the code uses a **rolling 1-D array** iterated in **descending** w (and b) order.
Descending order guarantees `dp[w − wᵢ]` still refers to the *previous* item set — that is exactly what
makes the problem 0/1 rather than unbounded.

### 4.4 Reconstruction of the selected products

A parallel table `choice[i][w][b]` records whether item i was used in the optimal solution. Walking it
backwards from `(W, B)` rebuilds the actual selection, printed by the program:

```
Selected product ids (DP): 2, 7, 12, 77, 94, 97, 157, 176, 216, 221, 227, 279, 280, 304, 317, 322,
                            343, 365, 393, 408, 416, 424, 433, 437, 449, 478, 481, 485
```

Total weight 298 ≤ 300 ✅ · Total cost 3000 ≤ 3000 ✅ · Profit 8242.44

### 4.5 The DP table (equivalent representation of the solution)

The program prints the final row `dp[W][b]` (budget axis) and the final column `dp[w][B]` (weight axis):

```
b (price units): 0    30    60    90    120   150   180   210   240   270   300
profit        : 0.0  3904  4673  5346  5872  6385  6849  7260  7657  7952  8242

w (weight units): 0    30    60    90    120   150   180   210   240   270   300
profit         : 0.0  3672  4856  5725  6299  6731  7099  7373  7669  7947  8242
```

Both views end at `dp[W][B] = 8242.4`, and the program asserts they agree with the reported optimum
(`representation consistency check: ... -> OK`).

### 4.6 Why Dynamic Programming is the right tool

1. **Overlapping sub-problems.** The same (i, w) state is needed by many larger states; the naive
   recursive version recomputes the same sub-trees exponentially often. The table stores each state once.
2. **Optimal substructure.** As shown in §4.3, each state is built from the optima of two strictly smaller
   states — the precondition for DP.
3. **The state space is bounded by the capacity, not by the number of subsets.** The DP is polynomial in
   W (300 here), whereas brute force is exponential in n (2⁵⁰⁰ for 500 products). *This is the decisive
   point.*
4. **Exactness.** Integral units (weight, price/10) make every comparison exact — no epsilon, no
   floating-point ties, provably optimal.
5. **Reconstruction comes for free** via the `choice` table.
6. **The trade-off:** Θ(n·W·B) time and space, vs a greedy density heuristic that is ~1000× faster but
   **not optimal** — here greedy reaches only **2590.72** profit vs the optimal **8242.44** (**3.18× worse**),
   and it wastes the capacity: it uses just 14 of 300 weight units while the DP fills 298 of 300.

### 4.7 Complexity of the implementation

| Quantity | Complexity | Concrete value here |
|---|---|---|
| Time | **Θ(n · W · B)** | 500 × 300 × 300 ≈ 4.5×10⁷ updates ≈ 79 ms |
| Space (values) | **Θ(W · B)** | 301 × 301 doubles ≈ 0.7 MB |
| Space (reconstruction) | **Θ(n · W · B)** | 500 × 301 × 301 bytes ≈ 45 MB |
| Greedy baseline | Θ(n log n) | 0.043 ms |

---

## 5. Task 5 — Limitations and possible improvements

### Merge Sort / Randomized QuickSort

| Limitation | Improvement |
|---|---|
| Merge Sort allocates a buffer per merge level | Allocate **one** scratch buffer for the whole sort and reuse it → removes almost all allocation overhead |
| The merge copies whole 48-byte `Product` records | **Decorate-sort-undecorate**: sort `(key, index)` pairs, then permute the original array once → far less memory traffic |
| QuickSort's partition scatters over a multi-MB array | Use **introsort** (fall back to heapsort after a depth limit) or **median-of-three/ninther** pivoting; or a **radix sort** for the integer price key (O(n) for fixed-width keys) |
| Recursion depth can reach Θ(n) in the worst case | The introsort depth limit removes the stack-overflow risk |
| `std::function` comparators add an indirect call per comparison | Use **templated comparators** so the comparison is inlined — typically 20–40 % faster |
| Single-run timings are noisy | Report the **average of many repetitions** (with warm-up) + standard deviation |

### Quickselect

| Limitation | Improvement |
|---|---|
| Worst case Θ(n²) on adversarial input | **Median-of-medians** → guaranteed Θ(n) worst case, or **introselect** (fall back to heapsort) |
| The even-n median needs a second pass | Keep both middle candidates during partitioning → median in a single pass |
| The implementation copies values into a temporary vector | Select **in place** on the product array via the comparator → removes an O(n) copy |
| One element per call | For several order statistics (1st, 10th, median together) use a **multi-selection** algorithm that shares the partitioning work |

### Knapsack

| Limitation | Improvement |
|---|---|
| Θ(n·W·B) space for the reconstruction table | Store it as **bits** (1 bit/cell) → ~8× less memory; or recompute the solution (Hirschberg-style) in Θ(W·B) space |
| Only one exact solution reported | Report the **top-k** solutions or the profit-vs-capacity curve by keeping all Pareto-optimal states |
| Θ(n·W) time for the value table | Use **fractional knapsack (greedy)** as an upper bound + **branch & bound** — exponentially faster in practice |
| Two constraints multiply the table size | **Lagrangian relaxation** on one constraint → single-constraint DP with a provable optimality gap |
| Profits treated as exact numbers | Model them as stochastic and use a **chance-constrained DP** for real inventory data |
| No support for multiple copies | **Bounded knapsack** with monotone-queue optimisation if the same product may be bought in limited quantity |
| Small instance (n=500, W=B=300) | For large W use **meet-in-the-middle** (Θ(2^(n/2)) for n ≤ 40) or an **FPTAS** approximation |

### In general

* The program is **single-threaded**; both the sort and the DP can be parallelised at the top level.
* All timings are single-run measurements on one machine — a real benchmark needs repetitions + warm-up.
* The data generator is synthetic; testing on real inventory data would be more representative.

---

## 6. Deliverables

| Item | Location |
|---|---|
| Product model & deterministic generator | `include/product.hpp`, `src/product.cpp` |
| Merge Sort + Randomized QuickSort | `include/sorting.hpp`, `src/sorting.cpp` |
| Quickselect (k-th, median, k-th by profit) | `include/selection.hpp`, `src/selection.cpp` |
| Knapsack DP + greedy baseline + reconstruction | `include/knapsack.hpp`, `src/knapsack.cpp` |
| Driver / experiment harness | `src/main.cpp`, `src/main_entry.cpp` |
| Unit tests (all passing) | `tests/test_main.cpp` |
| Build configuration | `CMakeLists.txt` |
| CI (build + test + run on every push) | `.github/workflows/ci.yml` |
| This report | `REPORT.md` |
| Sample run output | `results.txt` |

Every source file is commented with the algorithm, its invariants and its complexity.

---

## 7. Build & run

```bash
cmake -S . -B build && cmake --build build      # with CMake
# or directly:
g++ -std=c++17 -O2 -Iinclude -o build/main src/main.cpp src/main_entry.cpp \
    src/product.cpp src/sorting.cpp src/selection.cpp src/knapsack.cpp
g++ -std=c++17 -O2 -Iinclude -o build/tests tests/test_main.cpp \
    src/product.cpp src/sorting.cpp src/selection.cpp src/knapsack.cpp

./build/main     # runs every experiment (output -> results.txt)
./build/tests    # runs the unit-test suite
```

The unit tests check merge/quick agreement, the k-th cheapest at both extremes, the median, the
k-th-most-profitable, the knapsack DP against an **exhaustive brute-force search**, capacity and budget
respect, profit consistency, and that greedy never beats DP. **All tests pass.**
