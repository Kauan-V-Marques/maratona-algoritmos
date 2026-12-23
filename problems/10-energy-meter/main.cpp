// Energy Meter - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/ds/fenwick.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    algo::Fenwick fw(n);
    while (q--) {
        int type;
        std::int64_t x, y;
        std::cin >> type >> x >> y;
        if (type == 1)
            fw.add(static_cast<int>(x - 1), y);
        else
            std::cout << fw.range(static_cast<int>(x - 1), static_cast<int>(y)) << '\n';
    }
}
