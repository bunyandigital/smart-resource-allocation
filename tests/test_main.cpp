// Simple test harness (no external framework): checks correctness of
// every algorithm against brute-force ground truth.
#include "product.hpp"
#include "sorting.hpp"
#include "selection.hpp"
#include "knapsack.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

static int failures = 0;

static void check(bool cond, const std::string& name) {
    std::cout << (cond ? "[PASS] " : "[FAIL] ") << name << "\n";
    if (!cond) ++failures;
}

static bool isSortedBy(const std::vector<Product>& v,
                       const std::function<double(const Product&)>& key) {
    for (size_t i = 1; i < v.size(); ++i)
        if (key(v[i - 1]) > key(v[i])) return false;
    return true;
}

int main() {
    std::cout << "--- Unit tests ---\n";

    // --- Sorting ---
    for (int n : {0, 1, 2, 5, 37, 500, 5000}) {
        Inventory inv = generateInventory(n, 99);
        auto m = mergeSort(inv, byPrice);
        auto q = randomizedQuickSort(inv, byPrice);
        check(isSortedBy(m, byPrice), "merge sort ordered (n=" + std::to_string(n) + ")");
        check(isSortedBy(q, byPrice), "quick sort ordered (n=" + std::to_string(n) + ")");
        check(m.size() == q.size(), "same size (n=" + std::to_string(n) + ")");
        // Equal keys may be ordered differently, so compare the key
        // sequences (both algorithms must produce the same sorted order).
        bool same = true;
        for (size_t i = 0; i < m.size(); ++i)
            if (std::fabs(byPrice(m[i]) - byPrice(q[i])) > 1e-9) same = false;
        check(same, "merge == quick key order (n=" + std::to_string(n) + ")");

        auto mp = mergeSort(inv, byProfit);
        auto qp = randomizedQuickSort(inv, byProfit);
        check(isSortedBy(mp, byProfit), "merge sort ordered by profit (n=" + std::to_string(n) + ")");
        check(isSortedBy(qp, byProfit), "quick sort ordered by profit (n=" + std::to_string(n) + ")");
    }

    // --- Selection vs brute force ---
    for (int n : {1, 2, 3, 10, 101, 1000}) {
        Inventory inv = generateInventory(n, 5);
        std::vector<double> prices, profits;
        for (const auto& p : inv) { prices.push_back(p.price); profits.push_back(p.expectedProfit); }
        std::sort(prices.begin(), prices.end());
        std::sort(profits.begin(), profits.end());

        double medTruth = (n % 2) ? prices[n / 2]
                                  : (prices[n / 2] + prices[n / 2 - 1]) / 2.0;

        check(std::fabs(kthCheapest(inv, 0) - prices[0]) < 1e-9, "kth cheapest k=0 (n=" + std::to_string(n) + ")");
        check(std::fabs(kthCheapest(inv, n - 1) - prices[n - 1]) < 1e-9, "kth cheapest k=n-1 (n=" + std::to_string(n) + ")");
        check(std::fabs(medianPrice(inv) - medTruth) < 1e-9, "median (n=" + std::to_string(n) + ")");
        check(std::fabs(kthMostProfitable(inv, 0) - profits[n - 1]) < 1e-9, "kth most profitable k=0 (n=" + std::to_string(n) + ")");
    }

    // --- Knapsack: brute force on a small instance ---
    {
        Inventory inv = generateInventory(18, 3);
        double cap = 60.0, bud = 6000.0;
        KnapsackResult dp = knapsackDP(inv, cap, bud);

        double best = 0.0;
        for (unsigned mask = 0; mask < (1u << inv.size()); ++mask) {
            double w = 0, c = 0, p = 0;
            for (size_t i = 0; i < inv.size(); ++i)
                if (mask & (1u << i)) { w += inv[i].weight; c += inv[i].price; p += inv[i].expectedProfit; }
            if (w <= cap + 1e-9 && c <= bud + 1e-9 && p > best) best = p;
        }
        check(std::fabs(dp.maxProfit - best) < 1e-6, "knapsack DP matches brute force");

        double tw = 0, tc = 0, tp = 0;
        for (int id : dp.chosenIds) {
            for (const auto& p : inv) if (p.id == id) { tw += p.weight; tc += p.price; tp += p.expectedProfit; }
        }
        check(tw <= cap + 1e-9, "knapsack respects capacity");
        check(tc <= bud + 1e-9, "knapsack respects budget");
        check(std::fabs(tp - dp.maxProfit) < 1e-6, "knapsack reported profit matches selection");

        KnapsackResult g = knapsackGreedy(inv, cap, bud);
        check(g.maxProfit <= dp.maxProfit + 1e-9, "greedy is not better than DP");
    }

    std::cout << "\n" << (failures == 0 ? "ALL TESTS PASSED" : "FAILURES: " + std::to_string(failures)) << "\n";
    return failures == 0 ? 0 : 1;
}
