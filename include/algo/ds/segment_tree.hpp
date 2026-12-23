// Iterative (bottom-up) segment tree over an associative operation.
//
// Complexity: O(n) build, O(log n) point update and range query, O(n) memory.
#pragma once

#include <algorithm>
#include <cstdint>
#include <functional>
#include <limits>
#include <vector>

namespace algo {

template <typename T, typename Op>
class SegmentTree {
public:
    SegmentTree(const std::vector<T>& values, T identity, Op op = Op{})
        : n_(static_cast<int>(values.size())), identity_(identity), op_(op),
          tree_(2 * static_cast<size_t>(std::max(n_, 1)), identity) {
        for (int i = 0; i < n_; ++i) tree_[n_ + i] = values[i];
        for (int i = n_ - 1; i > 0; --i) tree_[i] = op_(tree_[2 * i], tree_[2 * i + 1]);
    }

    /// a[pos] = value
    void set(int pos, T value) {
        pos += n_;
        tree_[pos] = value;
        for (pos /= 2; pos >= 1; pos /= 2) tree_[pos] = op_(tree_[2 * pos], tree_[2 * pos + 1]);
    }

    /// op over the half-open range [l, r). Works for non-commutative ops.
    T query(int l, int r) const {
        T left = identity_, right = identity_;
        for (l += n_, r += n_; l < r; l /= 2, r /= 2) {
            if (l & 1) left = op_(left, tree_[l++]);
            if (r & 1) right = op_(tree_[--r], right);
        }
        return op_(left, right);
    }

    int size() const { return n_; }

private:
    int n_;
    T identity_;
    Op op_;
    std::vector<T> tree_;
};

struct MinOp {
    std::int64_t operator()(std::int64_t a, std::int64_t b) const { return std::min(a, b); }
};

using MinSegmentTree = SegmentTree<std::int64_t, MinOp>;

inline MinSegmentTree make_min_tree(const std::vector<std::int64_t>& v) {
    return MinSegmentTree(v, std::numeric_limits<std::int64_t>::max());
}

}  // namespace algo
