# Presentation Guide — 5 minutes, 6 slides

Everything you need to say, in order. Each slide: **what to show** → **what to say**.

---

## Slide 1 — The problem (30 s)

**Show:** the project title + the product fields.

**Say:**
> "A company has a large inventory. Each product has an ID, price, weight, priority and expected profit.
> I need to sort the inventory, find specific ranked products without sorting everything, and pick the most
> profitable set of products that fits a capacity and a budget. That's five tasks — let me walk through them."

---

## Slide 2 — Task 1: Merge Sort vs Randomized QuickSort (90 s)

**Show:** the timing table from `results.txt`.

**Say:**
> "Both algorithms sort by price and by expected profit, at four sizes. The program verifies at runtime that
> they produce exactly the same order — that's the 'both algorithms agree: YES' line.
>
> The interesting part: at 100,000 items on the price key, Merge Sort is 22.9 ms and QuickSort is 302 ms —
> a 13× gap. Both are Θ(n log n), so this is **not** a complexity difference, it's a **constant factor**:
> a product is 48 bytes, so the array is 4.8 MB, bigger than the cache. Merge Sort streams through memory;
> QuickSort's random pivot scatters around and thrashes the cache.
>
> And on the profit key QuickSort actually wins — 18.6 vs 25.7 ms — because profits are duplicated, so the
> random pivot splits the array almost perfectly in half. **Same complexity class, different constants,
> and the data decides which constant you pay.**"

**Key takeaway to say out loud:** *Merge Sort = guaranteed worst case + stable. QuickSort = smaller
constant, in-place, no buffer.*

---

## Slide 3 — Task 3: the recurrence and the Master Theorem (60 s)

**Show:** the pseudocode block + the Master Theorem table from `REPORT.md` §3.

**Say:**
> "Merge Sort is divide and conquer: divide into halves, conquer recursively, combine with a linear merge.
> That gives the recurrence **T(n) = 2T(n/2) + Θ(n)**.
>
> In the Master Theorem: a = 2, b = 2, and the merge is linear so d = 1. log₂2 = 1, so log_b a equals d —
> that's Case 2, and the answer is **Θ(n log n)**. The recursion tree says the same: log₂n levels, each
> level doing Θ(n) of merging.
>
> Randomized QuickSort picks a uniform random pivot, so E[T(n)] = (2/n)·Σ E[T(i)] + Θ(n), which solves to
> **Θ(n log n)** in expectation — same bound as Merge Sort, smaller constant, and no bad case."

**Check the theory-vs-experiment line:** *"10k → 100k is a 10× size increase and about 12× more time — that's
log growth, not linear. Theory and experiment agree."*

---

## Slide 4 — Task 2: selection is not sorting (60 s)

**Show:** the Task 2 table.

**Say:**
> "To find the 10th cheapest product, the median, or the k-th most profitable, you don't need a sort —
> you need Quickselect: the same partitioning as QuickSort, but it recurses into only one half and stops
> when the pivot lands on the target index. Expected Θ(n), in place, O(1) extra space.
>
> The speed-up over a full sort grows with n: 4.2× at 100 items, 17.6× at 10,000. That's exactly what the
> theory predicts — a sort does n log n work, Quickselect does about 2n.
>
> Every result is verified against a full sort at runtime and in the unit tests."

**One-line takeaway:** *a sort computes all n ranks; we need one.*

---

## Slide 5 — Task 4: the knapsack DP (90 s)

**Show:** the DP table output (the final row/column) and the DP vs greedy comparison.

**Say:**
> "The knapsack is: maximise total expected profit subject to total weight ≤ W and total price ≤ B.
> The DP state is DP[i][w] — best profit using the first i products with weight at most w — and the
> recurrence is: take the max of skipping the product and taking it.
>
> The recurrence is correct because those are the only two possibilities, and each one reduces to a smaller
> state — that's optimal substructure, which is exactly what DP needs.
>
> I implemented it with a rolling 1-D array iterated **descending** — that ordering is what makes it 0/1
> rather than unbounded. A parallel choice table lets me reconstruct the actual selected product IDs.
>
> Why DP and not greedy? Greedy by profit-per-weight is about 1000× faster but **not optimal**: it reached
> 2590 profit while DP reached 8242 — 3.18× better — and greedy wasted the capacity, using only 14 of 300
> weight units while DP filled 298 of 300. The decisive point is that the DP state space is bounded by the
> **capacity**, not by the 2⁵⁰⁰ possible subsets."

**Complexity to state clearly:** *time Θ(n·W·B) = 500×300×300 ≈ 4.5×10⁷ updates ≈ 79 ms; space Θ(W·B)
for values plus Θ(n·W·B) for reconstruction.*

---

## Slide 6 — Task 5: limitations, improvements, and the proof it works (60 s)

**Show:** the limitations tables in `REPORT.md` §5, then the test output.

**Say:**
> "Every algorithm has limits, and I listed improvements for each: the merge copies whole 48-byte records —
> decorate-sort-undecorate would fix that; QuickSort's worst case needs introsort; the DP reconstruction
> table is 45 MB and could be stored as bits; and for very large capacities, meet-in-the-middle or an
> approximation.
>
> To show correctness: the unit tests compare the DP against an exhaustive brute-force search, check the
> capacity and budget are respected, and confirm greedy never beats DP. **All tests pass** — and CI runs
> build + tests + the full experiment on every push."

---

## Cheat sheet — the numbers to know

| Fact | Value |
|---|---|
| Merge Sort @ 100k (price) | 22.9 ms |
| QuickSort @ 100k (price) | 302.1 ms |
| Merge Sort @ 100k (profit) | 25.7 ms |
| QuickSort @ 100k (profit) | 18.6 ms |
| Recurrence | `T(n) = 2T(n/2) + Θ(n)` → **Θ(n log n)** (Master Theorem Case 2) |
| QuickSort expected | **Θ(n log n)**, worst case Θ(n²) |
| Quickselect | expected **Θ(n)** — up to **17.6×** faster than a full sort |
| DP recurrence | `DP[i][w] = max(DP[i-1][w], pᵢ + DP[i-1][w−wᵢ])` |
| DP result | profit **8242.44**, weight 298/300, cost 3000/3000, 28 items |
| Greedy result | profit **2590.72** → **3.18× worse** |
| DP complexity | time **Θ(n·W·B)**, space **Θ(W·B)** + Θ(n·W·B) for reconstruction |

## Likely questions

**"Why is QuickSort slower if both are n log n?"**
Constant factors and the memory hierarchy — cache misses on a random partition over a 4.8 MB array. Same
complexity class, different constants.

**"Is QuickSort's worst case a problem?"**
Not with a random pivot: the probability of Θ(n²) is 0. But Merge Sort guarantees Θ(n log n) on *every*
input, which is why it's the safer choice in a latency-sensitive system.

**"Why not just sort and pick the last item?"**
A sort computes all n ranks (n log n, plus Θ(n) memory for merge sort); Quickselect computes one
(≈2n expected, O(1) space). The gap widens as n grows — measured up to 17.6×.

**"How do you know the DP answer is optimal?"**
The recurrence enumerates all possibilities (take / skip) over smaller optimal states, and the unit test
compares the DP against exhaustive brute force on small inputs — they match exactly.

**"What would you change for production?"**
Store the reconstruction table as bits, add branch & bound with the greedy solution as an upper bound,
parallelise, and benchmark with repetitions instead of single runs.
