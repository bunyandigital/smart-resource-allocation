#include "selection.hpp"
#include <algorithm>
#include <vector>
#include <cmath>

// Iterative Hoare-style Quickselect: expected O(n), worst case O(n^2).
double quickSelect(std::vector<double> values, int k) {
    if (values.empty()) return 0.0;
    if (k < 0) k = 0;
    if (k >= static_cast<int>(values.size())) k = static_cast<int>(values.size()) - 1;

    size_t left = 0, right = values.size() - 1;
    while (left < right) {
        // median-of-three pivot -> good behaviour on sorted / reversed input
        size_t mid = left + (right - left) / 2;
        double a = values[left], b = values[mid], c = values[right];
        double pivot = std::max(std::min(a, b), std::min(std::max(a, b), c));

        size_t i = left, j = right;
        while (i <= j) {
            while (values[i] < pivot) ++i;
            while (values[j] > pivot) --j;
            if (i <= j) std::swap(values[i++], values[j--]);
        }
        if (static_cast<size_t>(k) <= j)      right = j;
        else if (static_cast<size_t>(k) >= i) left = i;
        else             break;
    }
    return values[k];
}

double kthCheapest(const std::vector<Product>& items, int k) {
    std::vector<double> prices;
    prices.reserve(items.size());
    for (const auto& p : items) prices.push_back(p.price);
    return quickSelect(prices, k);
}

double medianPrice(const std::vector<Product>& items) {
    if (items.empty()) return 0.0;
    std::vector<double> prices;
    prices.reserve(items.size());
    for (const auto& p : items) prices.push_back(p.price);
    // For even n the median is the average of the two middle elements:
    // select n/2 and n/2 - 1.
    size_t n = prices.size();
    if (n % 2 == 1) return quickSelect(prices, static_cast<int>(n / 2));
    double hi = quickSelect(prices, static_cast<int>(n / 2));
    double lo = quickSelect(prices, static_cast<int>(n / 2) - 1);
    return (hi + lo) / 2.0;
}

double kthMostProfitable(const std::vector<Product>& items, int k) {
    std::vector<double> profits;
    profits.reserve(items.size());
    for (const auto& p : items) profits.push_back(p.expectedProfit);
    if (profits.empty()) return 0.0;
    // k-th most profitable == (n-k)-th smallest.
    int idx = static_cast<int>(profits.size()) - 1 - k;
    return quickSelect(profits, idx);
}
