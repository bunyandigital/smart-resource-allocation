#pragma once
#include "product.hpp"
#include <functional>

// Quickselect: returns the k-th smallest element (0-based) in expected O(n) time.
double quickSelect(std::vector<double> values, int k);

// Task 2 helpers
double kthCheapest(const std::vector<Product>& items, int k);        // k-th cheapest price
double medianPrice(const std::vector<Product>& items);                // median price
double kthMostProfitable(const std::vector<Product>& items, int k);   // k-th highest profit
