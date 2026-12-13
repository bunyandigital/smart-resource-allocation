#include "product.hpp"
#include <random>
#include <iostream>
#include <iomanip>

Inventory generateInventory(int n, uint64_t seed) {
    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<int> idDist(1, 1000000);
    // Prices are multiples of 10 and weights are integers so that the
    // knapsack DP (integer units) stays mathematically exact.
    std::uniform_int_distribution<int> priceDist(1, 100);      // price = 10 * priceDist
    std::uniform_int_distribution<int> weightDist(1, 50);
    std::uniform_int_distribution<int> prioDist(1, 5);
    std::uniform_real_distribution<double> profitDist(5.0, 500.0);

    Inventory inv;
    inv.reserve(n);
    for (int i = 0; i < n; ++i) {
        Product p;
        p.id = i + 1;
        p.price = 10.0 * priceDist(rng);
        p.weight = weightDist(rng);
        p.priority = prioDist(rng);
        p.expectedProfit = profitDist(rng) * (0.5 + 0.1 * p.priority);
        inv.push_back(p);
    }
    return inv;
}

void printProducts(const std::string& title, const std::vector<Product>& v) {
    std::cout << "\n=== " << title << " (" << v.size() << " items) ===\n";
    std::cout << std::left << std::setw(6) << "ID"
              << std::setw(12) << "Price" << std::setw(10) << "Weight"
              << std::setw(10) << "Priority" << std::setw(12) << "Profit" << "\n";
    std::cout << std::string(50, '-') << "\n";
    for (const auto& p : v) {
        std::cout << std::left << std::setw(6) << p.id
                  << std::fixed << std::setprecision(2)
                  << std::setw(12) << p.price << std::setw(10) << p.weight
                  << std::setw(10) << p.priority << std::setw(12) << p.expectedProfit << "\n";
    }
}
