#pragma once
#include <string>
#include <vector>
#include <cstdint>

// A single item in the company inventory.
struct Product {
    int    id;
    double price;
    double weight;
    int    priority;      // 1 (low) .. 5 (high)
    double expectedProfit;
};

using Inventory = std::vector<Product>;

// Generates `n` deterministic pseudo-random products (seeded by `seed`).
Inventory generateInventory(int n, uint64_t seed = 12345);

// Human readable print helper.
void printProducts(const std::string& title, const std::vector<Product>& v);
