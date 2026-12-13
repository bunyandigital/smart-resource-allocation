#include "sorting.hpp"
#include <algorithm>
#include <random>
#include <chrono>
#include <iostream>

namespace {
template <typename T>
void mergeRanges(std::vector<T>& a, std::vector<T>& buffer,
                 size_t left, size_t mid, size_t right,
                 const std::function<double(const T&)>& key) {
    size_t i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (key(a[i]) <= key(a[j])) buffer[k++] = a[i++];
        else                       buffer[k++] = a[j++];
    }
    while (i < mid)  buffer[k++] = a[i++];
    while (j < right) buffer[k++] = a[j++];
    for (size_t t = left; t < right; ++t) a[t] = buffer[t];
}

template <typename T>
void mergeSortRange(std::vector<T>& a, std::vector<T>& buffer,
                    size_t left, size_t right,
                    const std::function<double(const T&)>& key) {
    if (right - left <= 1) return;                 // base case
    size_t mid = left + (right - left) / 2;        // divide
    mergeSortRange(a, buffer, left, mid, key);     // conquer
    mergeSortRange(a, buffer, mid, right, key);    // conquer
    mergeRanges(a, buffer, left, mid, right, key);// combine
}

template <typename T>
void randomizedQuickSortRange(std::vector<T>& a, size_t left, size_t right,
                              const std::function<double(const T&)>& key,
                              std::mt19937_64& rng) {
    if (right - left <= 1) return;
    // Choose a uniformly random pivot -> expected balanced partitions.
    size_t pivotIdx = left + rng() % (right - left);
    std::swap(a[pivotIdx], a[right - 1]);
    T pivot = a[right - 1];
    size_t store = left;
    for (size_t i = left; i < right - 1; ++i) {
        if (key(a[i]) < key(pivot)) std::swap(a[i], a[store++]);
    }
    std::swap(a[store], a[right - 1]);
    randomizedQuickSortRange(a, left, store, key, rng);
    randomizedQuickSortRange(a, store + 1, right, key, rng);
}
} // namespace

std::vector<Product> mergeSort(const std::vector<Product>& items,
                               const std::function<double(const Product&)>& key) {
    std::vector<Product> a = items;
    std::vector<Product> buffer(a.size());
    mergeSortRange(a, buffer, 0, a.size(), key);
    return a;
}

std::vector<Product> randomizedQuickSort(const std::vector<Product>& items,
                                         const std::function<double(const Product&)>& key) {
    std::vector<Product> a = items;
    std::mt19937_64 rng(std::random_device{}());
    randomizedQuickSortRange(a, 0, a.size(), key, rng);
    return a;
}

double byPrice(const Product& p)  { return p.price; }
double byProfit(const Product& p) { return p.expectedProfit; }

std::vector<Product> sortProducts(const std::vector<Product>& items,
                                  const std::string& algorithm,
                                  const std::function<double(const Product&)>& key) {
    if (algorithm == "merge") return mergeSort(items, key);
    return randomizedQuickSort(items, key);
}
