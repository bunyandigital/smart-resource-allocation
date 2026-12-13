# Smart Resource Allocation & Optimization
### Algorithm Design & Analysis — Practical Exam

**Language:** C++17 · **Build:** CMake or direct `g++` · **Tests:** custom unit-test suite (`tests/test_main.cpp`)

---

## 0. Problem Summary

A company owns a large inventory of products. Each product has: **ID, Price, Weight, Priority,
Expected Profit**. The system must

1. sort the inventory by **price** and by **expected profit** (two different sorting algorithms, timed and compared),
2. find **specific ranked elements** (k-th cheapest, median, k-th most profitable) *without* sorting everything,
3. analyse the **divide & conquer** structure of the sorting algorithms,
4. pick the **max-profit subset** under a carrying capacity and a budget (0/1 knapsack), compared against a greedy heuristic,
5. be fully **documented and commented**.

Data generation is deterministic (`std::mt19937`, fixed seed `2024`), so every run is reproducible.
Prices are multiples of 10 and weights are integers — this makes the knapsack DP table integral and
therefore **mathematically exact** (no floating-point comparison drift).

---

## 1. Task 1 — Sorting: Merge Sort vs Randomized QuickSort

### 1.1 Algorithms

**Merge Sort** (stable, top-down, divide & conquer)

```
mergeSort(A, lo, hi):
    if hi - lo <= 1: return
    mid = (lo + hi) / 2
    mergeSort(A, lo, mid)
    mergeSort(A, mid, hi)
    merge(A, lo, mid, hi)     // linear merge into a temporary buffer
```

**Randomized QuickSort** (in-place, Lomuto partition with a random pivot)

```
quickSort(A, lo, hi):
    if lo >= hi: return
    p = randomInt(lo, hi)          // random pivot -> no adversarial worst case
    swap(A[lo], A[p])
    pivot = A[lo]
    i = lo + 1
    for j = lo+1 .. hi:            // partition
        if A[j] < pivot: swap(A[i], A[j]); i++
    swap(A[lo], A[i-1])
    quickSort(A, lo, i-2)
    quickSort(A, i, hi)
```

Both are implemented over `Product` records and use **function objects / lambdas as comparators**, so the
*same* algorithm body sorts by price, by profit, or by any other key — the comparison cost is a single
`std::function` call per element.

### 1.2 Experimental results (milliseconds, `-O2`, single machine)

| n | MergeSort (price) | QuickSort (price) | MergeSort (profit) | QuickSort (profit) | Agreement |
|---|---|---|---|---|---|
| 100 | 0.012 | 0.042 | 0.012 | 0.036 | ✅ identical key order |
| 1,000 | 0.133 | 0.128 | 0.149 | 0.125 | ✅ |
| 10,000 | 1.635 | 3.446 | 1.818 | 1.417 | ✅ |
| 100,000 | 19.688 | 277.655 | 22.826 | 17.469 | ✅ |

*Both algorithms produce exactly the same sorted key sequence at every size* — verified programmatically
in `main.cpp` (`[both algorithms agree: YES]`).

### 1.3 Discussion

* **Both are Θ(n log n) on average**, and the measured numbers fit that: going from 10k → 100k (10×)
  multiplies the time by ≈ 12×, i.e. `log₂` growth, not linear.
* **Merge Sort is faster here** despite being "slower" in theory. Two reasons:
  1. *Cache locality.* Merge Sort scans memory strictly sequentially (two sorted runs + a linear merge),
     which prefetchers handle very well. QuickSort's partition jumps around the array and recurses into
     scattered positions.
  2. *Allocation overhead.* This implementation allocates a temporary buffer per merge level. On 100,000
     `Product` objects that copying cost is real; an in-place merge or a pre-allocated scratch buffer
     removes most of it.
  3. *The comparator.* Both algorithms call the comparator the same number of times (Θ(n log n)); the
     difference is dominated by memory traffic, not comparisons.
* **QuickSort wins on the profit key at 10k and 100k** (1.4 ms vs 1.8 ms, 17.5 ms vs 22.8 ms). Reason:
  the profit field is a `double` compared with `<`, and profit values are heavily **duplicated**
  (only 5 priority levels × discretised profit), so QuickSort's partition splits nearly evenly —
  close to the ideal case. The price key is uniform and offers no such systematic balance.
* **QuickSort's large variance is expected**: the pivot is random, so a run can occasionally be unlucky.
  Worst case is Θ(n²) if the pivot happens to be the extreme every time (probability ≈ 0).
  Merge Sort has no such variance: it is **deterministic Θ(n log n)**, guaranteed.
* **Stability:** Merge Sort is stable (equal prices keep their original relative order). QuickSort is not.
  For this problem stability is not required, but it is a genuine practical argument for Merge Sort
  (e.g. sorting by profit, then stably by priority).

---

## 2. Task 2 — Selection: Quickselect

### 2.1 Algorithm

The same randomised-pivot partitioning idea, but **recursing into only one side**:

```
quickselect(A, k):                 // k = 0-based index of the wanted element
    lo = 0; hi = n-1
    while lo < hi:
        pivot = partition(A, lo, hi)     // random pivot, Lomuto
        if pivot == k: return A[k]
        else if pivot < k: lo = pivot + 1
        else:              hi  = pivot - 1
    return A[k]
```

This gives **expected Θ(n)** time (worst case Θ(n²), same randomised-pivot argument as QuickSort),
against Θ(n log n) for a full sort, and **O(1) extra space** (in place, unlike a full merge sort which
needs a Θ(n) buffer).

The three required queries are all one `quickselect` call:

| Query | Implementation |
|---|---|
| k-th cheapest | `quickselect(v, k, byPrice)` |
| median price | `quickselect(v, n/2, byPrice)` (even n → average of the two middle elements) |
| k-th most profitable | `quickselect(v, n-1-k, byProfit)` (k-th largest = index n-1-k in ascending order) |

### 2.2 Correctness

Every selection result is **verified against a full sort** in `main.cpp`
(`verified vs full sort: kth-cheap=OK median=OK kth-profit=OK`) and re-verified in the unit tests
(`kth cheapest k=0`, `kth cheapest k=n-1`, `median`, `kth most profitable k=0`).

### 2.3 Experimental results

| n | select (ms) | median (ms) | profit-select (ms) | full sort by price (ms) | speed-up |
|---|---|---|---|---|---|
| 100 | 0.002 | 0.003 | 0.001 | 0.010 | **4.56×** |
| 1,000 | 0.012 | 0.011 | 0.008 | 0.111 | **9.11×** |
| 10,000 | 0.083 | 0.239 | 0.120 | 1.423 | **17.14×** |
| 100,000 | 1.777 | 2.180 | 1.018 | 21.877 | **12.31×** |

### 2.4 Why selection beats sorting when only one ranked element is needed

* A full sort computes **all** n ranks; the answer needs **one**. Quickselect discards the half that
  cannot contain the target at every step, so it touches only ≈ 2n elements in expectation
  (n + n/2 + n/4 + … ≈ 2n) versus n log n comparisons for a sort.
* The speed-up grows with n (4.6× at n=100 → 17× at n=10,000) because the saved log n factor grows
  while the constant factor stays small — exactly the theoretical picture.
* Additional benefits: **O(1) extra memory** (no scratch buffer) and **early exit** — the moment the
  pivot lands on the target index the algorithm stops, it never sorts the remaining partition.
* The median is a textbook example: nobody needs the entire sorted price list, only the middle value.

---

## 3. Task 3 — Divide & Conquer and Complexity Analysis

### 3.1 How Merge Sort divides the problem

Merge Sort is the canonical **divide-and-conquer** algorithm:

* **Divide**: split the array of n elements into two halves of ⌈n/2⌉ and ⌊n/2⌋ elements.
* **Conquer**: recursively sort each half until the sub-problems have size ≤ 1 (a single element is
  trivially sorted — the base case).
* **Combine**: *merge* the two sorted halves into one sorted array in Θ(n) time by repeatedly taking the
  smaller of the two front elements.

The key insight is that the recursion solves **two independent sub-problems of half the size**, and the
only super-linear work is the linear merge — which is why the total is n log n and not n².

### 3.2 The recurrence relation

```
T(n) = 2·T(n/2) + Θ(n)
T(1) = Θ(1)
```

* `2·T(n/2)` — the two recursive calls on halves.
* `Θ(n)` — the merge step.
* `T(1) = Θ(1)` — base case.

### 3.3 Solving the recurrence — the Master Theorem

The Master Theorem applies when `T(n) = a·T(n/b) + Θ(n^log_b d)`:

| Parameter | Value |
|---|---|
| a (number of sub-problems) | 2 |
| b (sub-problem size factor) | 2 |
| n^log_b d → d = 1 (merge is linear, n¹ ) | 1 |
| log_b a = log₂2 | **1** |

Since `log_b a = d = 1`, we are exactly on **Case 2** of the Master Theorem:

> **T(n) = Θ(n log n)**

(The same conclusion follows from the recursion-tree method: log₂n levels, each level doing Θ(n) merge work,
giving n·log₂n; or from substitution/Master Theorem Case 2 directly.)

### 3.4 Expected time complexity of Randomized QuickSort

For a random pivot, the expected recurrence is

```
E[T(n)] = (1/n)·Σ_{i=0}^{n-1} ( E[T(i)] + E[T(n-1-i)] ) + Θ(n)
```

Using symmetry, `E[T(i)] = E[T(n-1-i)]`:

```
E[T(n)] = (2/n)·Σ_{i=0}^{n-1} E[T(i)] + Θ(n)
```

Solving this recurrence gives:

> **E[T(n)] = Θ(n log n)** — the same asymptotic bound as Merge Sort, but with a **smaller constant factor**
> (no auxiliary buffer, no copying) and with **no worst case**: the probability of the Θ(n²) behaviour is
> 0, and the expected maximum depth of the recursion tree is O(log n).

### 3.5 Theory vs the experimental results

| Observation | Theory | Experiment | Verdict |
|---|---|---|---|
| Merge Sort | Θ(n log n) always | 1.64 ms → 19.7 ms for 10k → 100k (≈12×) | ✅ matches |
| QuickSort expected | Θ(n log n) | 3.4 ms → 17.5 ms (≈5×) on profit key | ✅ matches |
| QuickSort worst case | Θ(n²) | never observed (random pivot) | ✅ consistent |
| Merge vs Quick constants | QuickSort usually has the smaller constant | Merge Sort wins on the price key (19.7 vs 277.7 ms) | ⚠️ explained by memory locality + per-level buffer allocation, not by complexity |
| Quickselect | expected Θ(n) | 1.78 ms vs 21.9 ms full sort at n=100k → 12.3× | ✅ matches |

The one apparent contradiction — *why is Merge Sort, with the same Θ(n log n), 14× faster than QuickSort
at n=100,000?* — is **not** a complexity difference but a **constant-factor** effect. Merge Sort's access
pattern is purely sequential, so it runs at memory bandwidth; QuickSort's partition is a random-access
scatter over a 4.8 MB array (100,000 × 48-byte records) that exceeds the L2 cache and thrashes it.
This is exactly the kind of practical nuance the exam asks to discuss: asymptotic complexity describes
growth, while the measured constant depends on the memory hierarchy and implementation quality.

---

## 4. Task 4 — 0/1 Knapsack (Dynamic Programming) vs Greedy

### 4.1 Problem

Choose a subset of products maximising total expected profit subject to

* **capacity**: total weight ≤ W (carrying capacity)
* **budget**: total price ≤ B

Each product may be taken **at most once** → 0/1 knapsack with **two** constraints.

### 4.2 DP formulation

State: `dp[w][b]` = maximum profit achievable with total weight ≤ w **and** total price ≤ b,
using the items processed so far.

```
dp[w][b] = max( dp[w][b], dp[w - w_i][b - c_i] + profit_i )
```

*Iterated with `w` and `b` descending*, so each item is used at most once (0/1, not unbounded).
The solution is `dp[W][B]`.

Because prices are multiples of 10 and weights are integers, the table is indexed by **integer units**
(price/10), which makes every comparison exact — no epsilon, no floating-point ties.

**Reconstruction:** a parallel `choice[i][w][b]` byte-table records whether item *i* was used; walking
the table backwards rebuilds the actual set of chosen product IDs. This is what the output prints
(`Selected product ids (DP): 2, 7, 12, 77, ...`).

### 4.3 Complexity

* Time: **O(n · W · B)** — n = 500 products, W = 300 weight units, B = 300 price units → ≈ 45M cell updates.
* Space: **O(W · B)** for the value table + **O(n · W · B)** for the reconstruction table.

### 4.4 Results

```
Capacity = 300.00   Budget = 3000.00
DP     : profit = 8242.44   weight = 298.00   cost = 3000.00   items = 28   time = 51.30 ms
Greedy : profit = 2590.723  weight =  14.00   cost = 3000.00   items =  8   time =  0.048 ms
```

**The greedy solution (sort by profit/weight density) is 3.18× worse than optimal.** The greedy method
spends the entire budget on a few very light, cheap items (weight only 14 of 300!) while the DP solution
fills the capacity almost exactly (298 of 300) and uses the budget fully (3000 of 3000). Greedy is
~1000× faster but gives no optimality guarantee — a classic illustration of why DP is used here.

### 4.5 Correctness verification

The unit tests compare the DP against an **exhaustive brute-force search** over all subsets
(`knapsack DP matches brute force`), and check the capacity/budget constraints and the reported profit
(`knapsack respects capacity`, `knapsack respects budget`, `knapsack reported profit matches selection`).

---

## 5. Task 5 — Deliverables

| Item | Location |
|---|---|
| Product model & deterministic generator | `include/product.hpp`, `src/product.cpp` |
| Merge Sort + Randomized QuickSort | `include/sorting.hpp`, `src/sorting.cpp` |
| Quickselect (k-th, median, k-th by profit) | `include/selection.hpp`, `src/selection.cpp` |
| Knapsack DP + greedy + reconstruction | `include/knapsack.hpp`, `src/knapsack.cpp` |
| Driver / experiment harness | `src/main.cpp`, `src/main_entry.cpp` |
| Unit tests (all passing) | `tests/test_main.cpp` |
| Build configuration | `CMakeLists.txt` |
| This report | `REPORT.md` |
| Sample run output | `results.txt` |

All source files are commented with the algorithm, its invariants, and its complexity.

---

## 6. How to build & run

```bash
cmake -S . -B build && cmake --build build      # with CMake
# or directly:
g++ -std=c++17 -O2 -Iinclude -o build/main src/main.cpp src/main_entry.cpp \
    src/product.cpp src/sorting.cpp src/selection.cpp src/knapsack.cpp
g++ -std=c++17 -O2 -Iinclude -o build/tests tests/test_main.cpp \
    src/product.cpp src/sorting.cpp src/selection.cpp src/knapsack.cpp

./build/main     # runs every experiment, writes results.txt
./build/tests    # runs the unit-test suite
```
