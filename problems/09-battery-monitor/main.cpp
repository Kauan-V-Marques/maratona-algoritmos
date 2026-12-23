// Battery Monitor - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/ds/segment_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<std::int64_t> a(n);
    for (auto& x : a) std::cin >> x;
    auto tree = algo::make_min_tree(a);
    while (q--) {
        int type;
        std::int64_t x, y;
        std::cin >> type >> x >> y;
        if (type == 1)
            tree.set(static_cast<int>(x - 1), y);
        else
            std::cout << tree.query(static_cast<int>(x - 1), static_cast<int>(y)) << '\n';
    }
}
