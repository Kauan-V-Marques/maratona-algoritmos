// Rising Signal - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/dp/lis.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<std::int64_t> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << algo::lis_length(a, /*strict=*/true) << '\n';
}
