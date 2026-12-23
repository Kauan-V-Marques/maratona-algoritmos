// Big Power - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/math/modpow.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        std::uint64_t a, b, m;
        std::cin >> a >> b >> m;
        std::cout << algo::modpow(a, b, m) << '\n';
    }
}
