#pragma once
#include "product.hpp"
#include <vector>

struct KnapsackResult {
    double maxProfit;
    double totalWeight;
    double totalCost;
    std::vector<int> chosenIds;   // product ids of the optimal selection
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
