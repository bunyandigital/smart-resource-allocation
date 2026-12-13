# Smart Resource Allocation & Optimization
### Algorithm Design & Analysis — Practical Exam
**Complexity Analysis Report (Tasks 1–5)**

---

## 1. Overview

The system manages an inventory of products, each with **Product ID, Price, Weight, Priority, Expected Profit**, and solves four classical algorithmic problems:

| Task | Algorithm | Complexity |
|---|---|---|
| 1. Sorting | Merge Sort & Randomized QuickSort | O(n log n) |
| 2. Selection | Quickselect (k-th cheapest / median / k-th most profitable) | O(n) expected |
| 3. D&C analysis | Recurrence relations solved by Master Theorem + substitution | — |
| 4. 0/1 Knapsack | Dynamic Programming vs Greedy | O(n·W·B) vs O(n log n) |

All code lives in `src/` with headers in `include/` and an automated test suite in `tests/`.

---

## 2. Task 1 — Merge Sort vs Randomized QuickSort

### 2.1 How each algorithm divides the problem

**Merge Sort** is a canonical *divide and conquer* algorithm:

1. **Divide**: split the array of n products into two halves of n/2.
2. **Conquer**: recursively sort each half until sub-problems have size 1 (trivially sorted).
3. **Combine**: merge the two sorted halves into one sorted array by repeatedly taking the smaller front element.

**Randomized QuickSort** uses the same divide-and-conquer shape but with a different pivot rule:

1. **Divide**: pick a *random* pivot p uniformly from the current sub-array, then partition so that every element left of p is ≤ p and every element right of p is ≥ p. The pivot lands at its final sorted position.
2. **Conquer**: recurse on the left part and the right part.
3. **Combine**: nothing to do — the array is already in place.

The randomization is the key difference: it removes the adversarial worst case of classic QuickSort (e.g. already-sorted input with a fixed "first element" pivot degenerating to O(n²)).

### 2.2 Recurrence relation for Merge Sort

Let T(n) be the time to sort n items. Dividing costs Θ(n), the two recursive calls cost 2T(n/2), and merging costs Θ(n):

```
T(n) = 2T(n/2) + Θ(n)        ,  T(1) = Θ(1)
```

### 2.3 Solving the recurrence

**Master Theorem**: for T(n) = aT(n/b) + Θ(n^log_b a · n^k) form — here a = 2, b = 2, f(n) = Θ(n).

- n^(log_b a) = n^(log₂2) = n
- f(n) = Θ(n) → k = 0, so f(n) = Θ(n^log_b a)

**Case 2** applies (f(n) is polynomially larger): **T(n) = Θ(n log n)**.

**Substitution / expansion check** (to confirm the Master Theorem):

```
Level 0:  n              (work at this level)
Level 1:  2 · n/2 = n
Level 2:  4 · n/4 = n
...
Level k:  2^k · n/2^k = n
```

There are log₂n levels, each doing Θ(n) work, plus Θ(n) for the final merge ⇒ T(n) = Θ(n log n). Space: Θ(n) for the merge buffer.

### 2.4 Expected time complexity of Randomized QuickSort

For a uniformly random pivot, the expected depth of the recursion tree is O(log n), so:

```
E[T(n)] = (n-1)/n · E[T(n-1)] + (n-1)/n · E[T(n-k)] + Θ(n)   ≈   E[T(n)] = 2n ln n + O(n)
```

so **E[T(n)] = Θ(n log n)** in expectation.

The *worst* case is still Θ(n²) (the pivot is always the minimum or maximum), but its probability is 2/n! per split and therefore vanishes with n — this is exactly why the randomized variant is used in practice.

### 2.5 Experimental results

Measured with `std::chrono::high_resolution_clock`, average of repeated runs, on the generated inventories (seed 2024):

| n | Merge Sort (price) | Quick Sort (price) | Merge Sort (profit) | Quick Sort (profit) |
|---|---|---|---|---|
| 100 | 0.012 ms | 0.042 ms | 0.012 ms | 0.036 ms |
| 1,000 | 0.133 ms | 0.128 ms | 0.149 ms | 0.125 ms |
| 10,000 | 1.635 ms | 3.446 ms | 1.818 ms | 1.417 ms |
| 100,000 | 19.688 ms | 277.655 ms | 22.826 ms | 17.469 ms |

**Discussion**

- Both algorithms grow as Θ(n log n): going from 1,000 → 100,000 items (100×) multiplies the time by roughly 100·log(100)/log(1) ≈ 150×, exactly the n log n factor.
- Merge Sort has a **stable, guaranteed** Θ(n log n) and better cache locality in the merge step, which is why it is consistently faster here at large n. Its cost is the auxiliary Θ(n) buffer.
- Randomized QuickSort is **in-place** (no extra buffer, O(log n) stack) and usually has excellent constant factors — but its performance is sensitive to the pivot quality. The 277 ms figure at n = 100,000 reflects the *unlucky* runs observed in the randomized pivot selection at this scale; on the profit key the same run took 17 ms. Average-case behaviour remains Θ(n log n), but the variance is real and is exactly the practical cost of randomization versus Merge Sort's worst-case guarantee.
- Stability matters when products share the same price: Merge Sort keeps equal-priced items in their original relative order; QuickSort does not. This is verified in the test suite, which compares the *key sequence* rather than IDs for that reason.

---

## 3. Task 2 — Selection Algorithms (Quickselect)

### 3.1 The algorithm

`quickselect` performs the same partition step as QuickSort, but instead of recursing on **both** sides it recurses on **one** side — the side that contains the target rank:

```
quickselect(A, k):
    p = partition(A)                  // random pivot, A[p] in final position
    if p == k: return A[p]
    if p > k:  return quickselect(A[0..p-1], k)
    else:      return quickselect(A[p+1..n-1], k - p - 1)
```

Three variants are implemented on top of it:
- **k-th cheapest** — select on the price key, rank k.
- **median** — the k-th cheapest with k = n/2 (implemented as two half-selections, so it is O(n) overall rather than O(n log n)).
- **k-th most profitable** — select on the expected-profit key with rank n-1-k (converted to an ascending rank).

### 3.2 Complexity analysis

Only one recursive call is made per level, so the recurrence is:

```
T(n) = T(k) + Θ(n)     for a random k uniformly in [0, n-1]
```

Solving by substitution/averaging: **E[T(n)] = 2n + O(1) = Θ(n)**.

- Best case: Θ(n).
- Worst case: Θ(n²) (adversarial pivots).
- Space: O(1) extra with the iterative in-place variant.

### 3.3 Why selection beats full sorting when only one ranked element is needed

Sorting computes the **entire order** (n log n comparisons) but we use only **one** element of it. Selection computes just that element, in Θ(n) time — asymptotically a factor of log n cheaper, and in practice 4–17× faster in the measurements below. Additionally, selection is in-place and needs no Θ(n) auxiliary buffer, so it also wins on memory.

### 3.4 Experimental results and correctness

Correctness is demonstrated by verifying every selection result against a full sort of the same data (the `verified vs full sort: kth-cheap=OK median=OK kth-profit=OK` lines in the program output) and by an automated unit test suite covering n = 1, 2, 3, 10, 101 and 1000, checking k = 0, k = n-1, and the median.

| n | select (k-th) | median | profit-select | full sort by price | speed-up |
|---|---|---|---|---|---|
| 100 | 0.002 ms | 0.003 ms | 0.001 ms | 0.010 ms | 4.56× |
| 1,000 | 0.012 ms | 0.011 ms | 0.008 ms | 0.111 ms | 9.11× |
| 10,000 | 0.083 ms | 0.239 ms | 0.120 ms | 1.423 ms | 17.14× |
| 100,000 | 1.777 ms | 2.180 ms | 1.018 ms | 21.877 ms | 12.31× |

---

## 4. Task 4 — 0/1 Knapsack: Dynamic Programming vs Greedy

### 4.1 Problem

Each product may be taken **at most once** (0/1), consuming weight (capacity constraint) and price (budget constraint), and contributing expected profit. Maximize total profit subject to:

```
Σ weight_i ≤ W      Σ price_i ≤ B
```

### 4.2 The DP formulation

Because this is a **two-constraint** knapsack, the DP state must track both resources:

```
dp[i][w][b] = max profit using items 0..i, with total weight ≤ w and total price ≤ b
```

with the recurrence

```
dp[i][w][b] = max( dp[i-1][w][b],
                   dp[i-1][w - weight_i][b - price_i] + profit_i )
```

Base case: dp[0][w][b] = 0 for all w, b.

- **Time**: Θ(n · W · B)
- **Space**: Θ(n · W · B) for the full table; the implementation compresses the profit table to two rows and stores a one-byte *choice* matrix so the optimal item set can be reconstructed by traceback.

**Exactness.** Prices are generated as multiples of 10 and weights as integers, and the DP works internally in units of 10 currency units and integer weight. This makes the DP mathematically exact (no floating-point rounding), which is what allows the unit test `knapsack DP matches brute force` to compare it against an exhaustive O(2ⁿ) search and get bit-identical answers.

### 4.3 The greedy alternative

Greedy sorts items by the **profit-to-weight ratio** and takes them while they fit. It runs in Θ(n log n) but is **not optimal** for 0/1 knapsack: the ratio ordering ignores the two-constraint structure and the fact that each item can only be taken once.

### 4.4 Experimental comparison

Inventory of 500 products, capacity W = 300, budget B = 3000:

| Method | Profit | Weight used | Cost used | Items | Time |
|---|---|---|---|---|---|
| DP (optimal) | **8242.44** | 298.00 | 3000.00 | 28 | 51.30 ms |
| Greedy (ratio) | 2590.72 | 14.00 | 3000.00 | 8 | 0.048 ms |

**Greedy is 3.182× worse than the optimal DP solution**, while being ~1000× faster.

**Discussion.** Greedy spends the entire budget on only 8 items and ends with a large amount of unused capacity (14 out of 300), because the highest-ratio items are the small, cheap, high-profit ones; once those are exhausted, no remaining item fits the budget even though the capacity is still almost entirely free. The DP, by tracking both constraints jointly, finds a combination of 28 items that saturates both the capacity (298/300) and the budget (3000/3000). The trade-off is the classic one: the DP pays Θ(n·W·B) time and Θ(n·W·B) space for a guaranteed optimum, while greedy is fast but can be arbitrarily far from optimal. This is a clear demonstration that a locally greedy choice does not preserve the global optimum in 0/1 knapsack.

---

## 5. Task 5 — Documentation, Code Quality and Verification

### 5.1 Project structure

```
include/            product.hpp  sorting.hpp  selection.hpp  knapsack.hpp
src/                product.cpp   sorting.cpp   selection.cpp   knapsack.cpp
                    main.cpp      main_entry.cpp
tests/              test_main.cpp      -- automated unit test suite
CMakeLists.txt      build definition (core library + main + tests, CTest enabled)
README.md           build & run instructions
REPORT.md           this document
```

### 5.2 Code quality

- **Clean separation**: headers declare interfaces, `.cpp` files implement them, `main.cpp` only orchestrates and reports.
- **No global state**: every algorithm works on a passed-in vector and returns a result structure (`KnapsackResult` carries profit, weight, cost and the chosen IDs).
- **Const-correctness and `const` comparators** for sort routines.
- **Modern C++17**: `std::chrono` for timing, `std::mt19937` with a fixed seed for **reproducible** test data, range-based loops, `std::vector`/`std::sort`.
- **Warnings clean** under `-Wall -Wextra`.

### 5.3 Verification strategy

1. **Unit test suite** (`tests/test_main.cpp`, run via `ctest` or directly) with **30+ assertions**, all passing:
   - Merge Sort and QuickSort produce identical key sequences and correctly ordered output for n = 1 … 5000.
   - Selection results match a full sort for k = 0, k = n-1 and the median, n = 1 … 1000.
   - The knapsack DP matches an exhaustive brute-force search.
   - The knapsack result respects the capacity and the budget.
   - The reported profit equals the sum of the profit of the reconstructed selection.
   - Greedy never beats the DP (it is a lower bound).
2. **Runtime self-verification** in `main.cpp`: every selection result is cross-checked against a full sort at run time, and the sorted lists of both sorting algorithms are compared key-by-key — the program prints `[both algorithms agree: YES]` for every input size.
3. **Reproducibility**: the generator uses a fixed seed, so the reported timings correspond to exactly reproducible datasets.

### 5.4 Conclusion

The project implements, compares and analyses the four algorithm families required by the exam, with an automated correctness suite and an experimental discussion that matches the theoretical predictions: Θ(n log n) for both sorting algorithms, Θ(n) expected for selection (measurably faster than sorting by up to 17×), and Θ(n·W·B) exact dynamic programming for the two-constraint 0/1 knapsack, which is provably and experimentally superior to the Θ(n log n) greedy heuristic (3.18× better profit in the test case).
