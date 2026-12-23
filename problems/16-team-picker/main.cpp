// Team Picker - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/math/combinatorics.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    std::vector<std::pair<int, int>> qs(q);
    int max_n = 1;
    for (auto& [n, k] : qs) {
        std::cin >> n >> k;
        max_n = std::max(max_n, n);
    }
    const algo::Binomial binom(max_n);
    for (const auto& [n, k] : qs) std::cout << binom.choose(n, k) << '\n';
}
