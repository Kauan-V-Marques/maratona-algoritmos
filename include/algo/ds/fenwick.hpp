// Fenwick tree (Binary Indexed Tree) for prefix sums with point updates.
//
// Complexity: O(log n) add and prefix query, O(n) memory and build.
#pragma once

#include <cstdint>
#include <vector>

namespace algo {

class Fenwick {
public:
    explicit Fenwick(int n) : tree_(n + 1, 0) {}

    /// Linear-time construction from initial values.
    explicit Fenwick(const std::vector<std::int64_t>& values) : tree_(values.size() + 1, 0) {
        const int n = static_cast<int>(values.size());
        for (int i = 1; i <= n; ++i) {
            tree_[i] += values[i - 1];
            const int parent = i + (i & -i);
            if (parent <= n) tree_[parent] += tree_[i];
        }
    }

    /// a[pos] += delta (0-indexed)
    void add(int pos, std::int64_t delta) {
        for (int i = pos + 1; i < static_cast<int>(tree_.size()); i += i & -i) tree_[i] += delta;
    }

    /// sum of a[0..count)
    std::int64_t prefix(int count) const {
        std::int64_t s = 0;
        for (int i = count; i > 0; i -= i & -i) s += tree_[i];
        return s;
    }

    /// sum of a[l..r)
    std::int64_t range(int l, int r) const { return prefix(r) - prefix(l); }

    int size() const { return static_cast<int>(tree_.size()) - 1; }

private:
    std::vector<std::int64_t> tree_;
};

}  // namespace algo
