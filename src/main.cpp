#include "main.hpp"
#include "product.hpp"
#include "sorting.hpp"
#include "selection.hpp"
#include "knapsack.hpp"

#include <algorithm>
#include <cmath>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace {

using Clock = std::chrono::high_resolution_clock;

double elapsedMs(Clock::time_point a, Clock::time_point b) {
    return std::chrono::duration<double, std::milli>(b - a).count();
}

// ---------------------------------------------------------------- Task 1
void task1Sorting() {
    std::cout << "\n#############################################################\n";
    std::cout << "#  TASK 1 - MERGE SORT vs RANDOMIZED QUICKSORT\n";
    std::cout << "#############################################################\n";

    const std::vector<int> sizes = {100, 1000, 10000, 100000};

    // Table of timings (ms) for both keys.
    std::cout << "\n--- Execution time comparison (milliseconds) ---\n";
    std::cout << std::left << std::setw(12) << "Size"
              << std::setw(18) << "MergeSort(price)"
              << std::setw(18) << "QuickSort(price)"
              << std::setw(18) << "MergeSort(profit)"
              << std::setw(18) << "QuickSort(profit)" << "\n";
    std::cout << std::string(84, '-') << "\n";

    for (int n : sizes) {
        Inventory inv = generateInventory(n, 42);

        auto t0 = Clock::now();
        auto mPrice = mergeSort(inv, byPrice);
        auto t1 = Clock::now();
        auto qPrice = randomizedQuickSort(inv, byPrice);
        auto t2 = Clock::now();
        auto mProfit = mergeSort(inv, byProfit);
        auto t3 = Clock::now();
        auto qProfit = randomizedQuickSort(inv, byProfit);
        auto t4 = Clock::now();

        double mP = elapsedMs(t0, t1), qP = elapsedMs(t1, t2);
        double mF = elapsedMs(t2, t3), qF = elapsedMs(t3, t4);

        std::cout << std::left << std::setw(12) << n
                  << std::fixed << std::setprecision(3)
                  << std::setw(18) << mP << std::setw(18) << qP
                  << std::setw(18) << mF << std::setw(18) << qF << "\n";

        // correctness: both algorithms must produce identical orders
        bool same = (mPrice.size() == qPrice.size());
        for (size_t i = 0; same && i < mPrice.size(); ++i)
            if (std::fabs(byPrice(mPrice[i]) - byPrice(qPrice[i])) > 1e-9 ||
                std::fabs(byProfit(mProfit[i]) - byProfit(qProfit[i])) > 1e-9) same = false;
        std::cout << "           [both algorithms agree: " << (same ? "YES" : "NO") << "]\n";

        if (n == 100) {
            printProducts("Sorted by price (Merge Sort) - first 10",
                          std::vector<Product>(mPrice.begin(), mPrice.begin() + 10));
            printProducts("Sorted by expected profit (Randomized QuickSort) - first 10",
                          std::vector<Product>(qProfit.begin(), qProfit.begin() + 10));
        }
    }
}

// ---------------------------------------------------------------- Task 2
void task2Selection() {
    std::cout << "\n#############################################################\n";
    std::cout << "#  TASK 2 - SELECTION ALGORITHMS (QUICKSELECT)\n";
    std::cout << "#############################################################\n";

    for (int n : {100, 1000, 10000, 100000}) {
        Inventory inv = generateInventory(n, 7);

        auto t0 = Clock::now();
        double kthCheap = kthCheapest(inv, 10);
        auto t1 = Clock::now();
        double med = medianPrice(inv);
        auto t2 = Clock::now();
        double kthProf = kthMostProfitable(inv, 10);
        auto t3 = Clock::now();

        // Verification against a full sort (ground truth).
        std::vector<double> prices, profits;
        for (const auto& p : inv) { prices.push_back(p.price); profits.push_back(p.expectedProfit); }
        std::sort(prices.begin(), prices.end());
        std::sort(profits.begin(), profits.end());
        double medTruth = (prices.size() % 2)
            ? prices[prices.size() / 2]
            : (prices[prices.size() / 2] + prices[prices.size() / 2 - 1]) / 2.0;

        std::cout << std::left << std::setw(10) << n
                  << "  kth-cheapest(10th) = " << std::fixed << std::setprecision(2) << kthCheap
                  << "  | median = " << med
                  << "  | kth-most-profitable = " << kthProf << "\n"
                  << std::setw(10) << ""
                  << "  times(ms): select=" << std::setprecision(3) << elapsedMs(t0, t1)
                  << "  median=" << elapsedMs(t1, t2)
                  << "  profit-select=" << elapsedMs(t2, t3) << "\n"
                  << std::setw(10) << ""
                  << "  verified vs full sort: kth-cheap="
                  << (std::fabs(kthCheap - prices[10]) < 1e-9 ? "OK" : "FAIL")
                  << "  median=" << (std::fabs(med - medTruth) < 1e-9 ? "OK" : "FAIL")
                  << "  kth-profit="
                  << (std::fabs(kthProf - profits[profits.size() - 1 - 10]) < 1e-9 ? "OK" : "FAIL")
                  << "\n";

        // Selection vs full sorting, for the same dataset.
        auto t4 = Clock::now();
        auto sorted = mergeSort(inv, byPrice);
        auto t5 = Clock::now();
        double sortMs = elapsedMs(t4, t5);
        std::cout << std::setw(10) << ""
                  << "  full sort by price took " << std::setprecision(3) << sortMs
                  << " ms  ->  selection is " << std::setprecision(2)
                  << (sortMs / std::max(1e-9, elapsedMs(t0, t1))) << "x faster\n";
        (void)sorted;
    }
}

// ---------------------------------------------------------------- Task 4
void task4Knapsack() {
    std::cout << "\n#############################################################\n";
    std::cout << "#  TASK 4 - 0/1 KNAPSACK (DYNAMIC PROGRAMMING) vs GREEDY\n";
    std::cout << "#############################################################\n";

    Inventory inv = generateInventory(500, 2024);
    // Capacity (weight units) and budget (price units) kept small enough for
    // the O(n * W * B) DP table to fit comfortably in memory.
    double capacity = 300.0;
    double budget   = 3000.0;

    auto t0 = Clock::now();
    KnapsackResult dp = knapsackDP(inv, capacity, budget);
    auto t1 = Clock::now();
    KnapsackResult gr = knapsackGreedy(inv, capacity, budget);
    auto t2 = Clock::now();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Capacity = " << capacity << "   Budget = " << budget << "\n\n";
    std::cout << "DP     : profit=" << dp.maxProfit
              << " weight=" << dp.totalWeight
              << " cost=" << dp.totalCost
              << " items=" << dp.chosenIds.size()
              << "  time=" << std::setprecision(3) << elapsedMs(t0, t1) << " ms\n";
    std::cout << "Greedy : profit=" << gr.maxProfit
              << " weight=" << gr.totalWeight
              << " cost=" << gr.totalCost
              << " items=" << gr.chosenIds.size()
              << "  time=" << elapsedMs(t1, t2) << " ms\n";
    std::cout << "Greedy is "
              << (gr.maxProfit > 0 ? (dp.maxProfit / gr.maxProfit) : 0)
              << "x worse than the optimal DP solution.\n";

    std::cout << "\nSelected product ids (DP): ";
    for (size_t i = 0; i < dp.chosenIds.size() && i < 40; ++i)
        std::cout << dp.chosenIds[i] << (i + 1 < dp.chosenIds.size() ? ", " : "");
    std::cout << "\n";

    // "Dynamic Programming table or an equivalent representation of the solution":
    // print the final row dp[W][b] (budget axis) and final column dp[w][B]
    // (weight axis) of the DP table, sampled so the output stays readable.
    std::cout << "\n--- DP table representation (final row: dp[W][b], budget axis) ---\n";
    std::cout << "  b (price units):";
    const int bStep = std::max(1, dp.budgetUnits / 10);
    for (int b = 0; b <= dp.budgetUnits; b += bStep) std::cout << std::setw(9) << b;
    std::cout << "\n  profit        :";
    for (int b = 0; b <= dp.budgetUnits; b += bStep)
        std::cout << std::setw(9) << std::fixed << std::setprecision(1) << dp.finalRow[b];
    std::cout << "\n  (last column b=" << dp.budgetUnits << " -> dp[W][B] = "
              << dp.finalRow[dp.budgetUnits] << ")\n";

    std::cout << "\n--- DP table representation (final column: dp[w][B], weight axis) ---\n";
    std::cout << "  w (weight units):";
    const int wStep = std::max(1, dp.capacityUnits / 10);
    for (int w = 0; w <= dp.capacityUnits; w += wStep) std::cout << std::setw(9) << w;
    std::cout << "\n  profit         :";
    for (int w = 0; w <= dp.capacityUnits; w += wStep)
        std::cout << std::setw(9) << std::fixed << std::setprecision(1) << dp.finalColumn[w];
    std::cout << "\n  (last row w=" << dp.capacityUnits << " -> dp[W][B] = "
              << dp.finalColumn[dp.capacityUnits] << ")\n";

    // Sanity: the two representations must agree on the optimal value.
    std::cout << "\n  representation consistency check: finalRow[B]="
              << dp.finalRow[dp.budgetUnits] << "  finalColumn[W]="
              << dp.finalColumn[dp.capacityUnits] << "  reported profit="
              << dp.maxProfit
              << "  -> " << ((std::fabs(dp.finalRow[dp.budgetUnits] - dp.maxProfit) < 1e-6 &&
                             std::fabs(dp.finalColumn[dp.capacityUnits] - dp.maxProfit) < 1e-6)
                                ? "OK" : "MISMATCH") << "\n";
}

// ---------------------------------------------------------------- Task 3 & 5
void writeReport() {
    std::cout << "\n#############################################################\n";
    std::cout << "#  TASK 3 & TASK 5 - COMPLEXITY ANALYSIS (written to REPORT.md)\n";
    std::cout << "#############################################################\n";
    std::cout << "See REPORT.md for the full written analysis:\n";
    std::cout << "  1. Merge Sort vs Randomized QuickSort comparison\n";
    std::cout << "  2. Theoretical vs experimental time complexity\n";
    std::cout << "  3. Explanation of the implemented selection algorithm (Quickselect)\n";
    std::cout << "  4. Why Dynamic Programming fits the 0/1 knapsack problem\n";
    std::cout << "  5. Limitations of the algorithms and possible improvements\n";
}

} // namespace

int runProgram(int argc, char** argv) {
    bool onlyTests = false;
    for (int i = 1; i < argc; ++i)
        if (std::string(argv[i]) == "--tests") onlyTests = true;

    std::cout << "=========================================================\n";
    std::cout << "  Smart Resource Allocation & Optimization\n";
    std::cout << "  Algorithm Design & Analysis - Practical Exam\n";
    std::cout << "=========================================================\n";

    if (!onlyTests) {
        task1Sorting();
        task2Selection();
        task4Knapsack();
        writeReport();
    }
    return 0;
}
