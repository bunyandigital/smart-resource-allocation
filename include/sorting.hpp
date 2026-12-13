#pragma once
#include "product.hpp"
#include <string>
#include <vector>
#include <functional>

// ---------- Merge Sort ----------
std::vector<Product> mergeSort(const std::vector<Product>& items,
                               const std::function<double(const Product&)>& key);

// ---------- Randomized QuickSort ----------
// Random pivot -> expected O(n log n) even on adversarial input.
std::vector<Product> randomizedQuickSort(const std::vector<Product>& items,
                                         const std::function<double(const Product&)>& key);

// Keys
double byPrice(const Product& p);
double byProfit(const Product& p);

// Sorts `items` in place using the given algorithm name ("merge" or "quick").
std::vector<Product> sortProducts(const std::vector<Product>& items,
                                  const std::string& algorithm,
                                  const std::function<double(const Product&)>& key);
