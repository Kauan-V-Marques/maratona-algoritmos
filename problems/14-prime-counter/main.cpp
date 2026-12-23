// Prime Counter - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/math/sieve.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    std::vector<std::pair<int, int>> qs(q);
    int max_r = 2;
    for (auto& [l, r] : qs) {
        std::cin >> l >> r;
        max_r = std::max(max_r, r);
    }
    const algo::Sieve sieve(max_r);
    std::vector<int> prefix(max_r + 1, 0);
    for (int i = 1; i <= max_r; ++i) prefix[i] = prefix[i - 1] + (sieve.is_prime(i) ? 1 : 0);
    for (const auto& [l, r] : qs) std::cout << prefix[r] - prefix[l - 1] << '\n';
}
