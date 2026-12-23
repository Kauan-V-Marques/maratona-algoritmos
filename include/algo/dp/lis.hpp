// Longest increasing subsequence (patience sorting).
//
// tails[k] = smallest possible last element of an increasing subsequence of
// length k + 1. Binary search keeps it sorted.
// Complexity: O(n log n) time, O(n) memory.
#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>

namespace algo {

/// strict = true  -> strictly increasing (a < b)
/// strict = false -> non-decreasing (a <= b)
inline int lis_length(const std::vector<std::int64_t>& a, bool strict = true) {
    std::vector<std::int64_t> tails;
    tails.reserve(a.size());
    for (std::int64_t x : a) {
        auto it = strict ? std::lower_bound(tails.begin(), tails.end(), x)
                         : std::upper_bound(tails.begin(), tails.end(), x);
        if (it == tails.end())
            tails.push_back(x);
        else
            *it = x;
    }
    return static_cast<int>(tails.size());
}

}  // namespace algo
