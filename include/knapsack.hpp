#pragma once
#include "product.hpp"
#include <vector>

struct KnapsackResult {
    double maxProfit;
    double totalWeight;
    double totalCost;
    std::vector<int> chosenIds;   // product ids of the optimal selection

    // "Equivalent representation of the solution" (Task 4, expected output):
    // finalRow[b] = dp[W][b] -> best profit attainable with the full weight
    // capacity W and a budget of b price units, for every b in [0, B].
    // finalColumn[w] = dp[w][B] -> same idea along the weight axis.
    std::vector<double> finalRow;
    std::vector<double> finalColumn;
    int capacityUnits = 0;   // W
    int budgetUnits   = 0;   // B
};

// 0/1 Knapsack solved with bottom-up dynamic programming.
// Objective: maximise total expected profit under a weight (capacity) limit
// and an optional price (budget) limit.
// capacity  : maximum total weight allowed
// budget    : maximum total price allowed (<=0 means "no budget constraint")
KnapsackResult knapsackDP(const std::vector<Product>& items,
                           double capacity,
                           double budget = -1.0);

// Greedy (value-density) baseline for comparison: pick by profit/weight ratio.
KnapsackResult knapsackGreedy(const std::vector<Product>& items,
                               double capacity,
                               double budget = -1.0);
