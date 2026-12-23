// 0/1 knapsack with a 1D rolling array.
//
// Complexity: O(n * W) time, O(W) memory.
#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>

namespace algo {

struct Item {
    int weight;
    std::int64_t value;
};

/// Maximum total value using each item at most once with total weight <= capacity.
inline std::int64_t knapsack_01(const std::vector<Item>& items, int capacity) {
    std::vector<std::int64_t> best(capacity + 1, 0);
    for (const Item& it : items) {
        // Iterate capacity downwards so each item is used at most once.
        for (int c = capacity; c >= it.weight; --c)
            best[c] = std::max(best[c], best[c - it.weight] + it.value);
    }
    return best[capacity];
}

}  // namespace algo
