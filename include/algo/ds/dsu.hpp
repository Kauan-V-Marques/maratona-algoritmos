// Disjoint Set Union (union-find) with path compression and union by size.
//
// Complexity: O(alpha(n)) amortized per operation, O(n) memory.
#pragma once

#include <numeric>
#include <utility>
#include <vector>

namespace algo {

class DSU {
public:
    explicit DSU(int n) : parent_(n), size_(n, 1), components_(n) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    int find(int x) {
        while (parent_[x] != x) {
            parent_[x] = parent_[parent_[x]];  // path halving
            x = parent_[x];
        }
        return x;
    }

    /// Merges the sets of a and b. Returns false if they were already joined.
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size_[a] < size_[b]) std::swap(a, b);
        parent_[b] = a;
        size_[a] += size_[b];
        --components_;
        return true;
    }

    bool same(int a, int b) { return find(a) == find(b); }
    int size_of(int x) { return size_[find(x)]; }
    int components() const { return components_; }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
    int components_;
};

}  // namespace algo
