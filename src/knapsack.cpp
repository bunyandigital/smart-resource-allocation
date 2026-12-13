#include "knapsack.hpp"
#include <algorithm>
#include <cmath>
#include <vector>

namespace {
// Scaling constants: price is stored in units of 10 currency units,
// weight is already an integer in the generated data.
constexpr double PRICE_UNIT = 10.0;
}

KnapsackResult knapsackDP(const std::vector<Product>& items,
                           double capacity, double budget) {
    KnapsackResult res{0.0, 0.0, 0.0, {}};
    const int n = static_cast<int>(items.size());
    if (n == 0 || capacity <= 0) return res;

    const int W = static_cast<int>(std::floor(capacity));                 // weight units
    const int B = (budget > 0)
        ? static_cast<int>(std::floor(budget / PRICE_UNIT))              // budget units
        : 0;

    std::vector<int> wi(n), ci(n);
    for (int i = 0; i < n; ++i) {
        wi[i] = static_cast<int>(std::floor(items[i].weight));
        ci[i] = static_cast<int>(std::floor(items[i].price / PRICE_UNIT));
    }

    // dp[w][b] = best profit using the items processed so far,
    // total weight <= w and total price <= b units.
    std::vector<double> dp(static_cast<size_t>(W + 1) * (B + 1), 0.0);
    // choice[i][w][b] = true  <=>  item i is part of an optimal solution
    // for capacity (w, b) using items 0..i.
    std::vector<unsigned char> choice(static_cast<size_t>(n) * (W + 1) * (B + 1), 0);

    auto idx = [&](int w, int b) { return static_cast<size_t>(w) * (B + 1) + b; };

    for (int i = 0; i < n; ++i) {
        if (wi[i] > W || ci[i] > B) continue;
        for (int w = W; w >= wi[i]; --w) {
            for (int b = B; b >= ci[i]; --b) {
                size_t here = idx(w, b);
                double cand = dp[idx(w - wi[i], b - ci[i])] + items[i].expectedProfit;
                if (cand > dp[here] + 1e-12) {
                    dp[here] = cand;
                    choice[static_cast<size_t>(i) * (W + 1) * (B + 1) + here] = 1;
                }
            }
        }
    }

    res.maxProfit = dp[idx(W, B)];
    res.capacityUnits = W;
    res.budgetUnits   = B;

    // Keep an equivalent representation of the solution (last row / column
    // of the DP table) so it can be displayed without dumping the whole table.
    res.finalRow.reserve(B + 1);
    for (int b = 0; b <= B; ++b) res.finalRow.push_back(dp[idx(W, b)]);
    res.finalColumn.reserve(W + 1);
    for (int w = 0; w <= W; ++w) res.finalColumn.push_back(dp[idx(w, B)]);

    // Traceback: walk the items backwards and rebuild the chosen set.
    int w = W, b = B;
    for (int i = n - 1; i >= 0; --i) {
        size_t off = static_cast<size_t>(i) * (W + 1) * (B + 1);
        if (w < wi[i] || b < ci[i]) continue;
        if (choice[off + idx(w, b)]) {
            res.chosenIds.push_back(items[i].id);
            res.totalWeight += items[i].weight;
            res.totalCost  += items[i].price;
            w -= wi[i];
            b -= ci[i];
        }
    }
    std::sort(res.chosenIds.begin(), res.chosenIds.end());
    return res;
}

KnapsackResult knapsackGreedy(const std::vector<Product>& items,
                               double capacity, double budget) {
    KnapsackResult res{0.0, 0.0, 0.0, {}};
    std::vector<const Product*> pool;
    for (const auto& p : items) pool.push_back(&p);
    std::sort(pool.begin(), pool.end(),
              [](const Product* a, const Product* b) {
                  double ra = a->expectedProfit / a->weight;
                  double rb = b->expectedProfit / b->weight;
                  if (ra != rb) return ra > rb;
                  return a->expectedProfit > b->expectedProfit;
              });
    for (const Product* p : pool) {
        if (res.totalWeight + p->weight > capacity) continue;
        if (budget > 0 && res.totalCost + p->price > budget) continue;
        res.chosenIds.push_back(p->id);
        res.totalWeight += p->weight;
        res.totalCost  += p->price;
        res.maxProfit  += p->expectedProfit;
    }
    std::sort(res.chosenIds.begin(), res.chosenIds.end());
    return res;
}
