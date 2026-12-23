// Log Scanner - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/strings/kmp.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string text, pattern;
    std::cin >> text >> pattern;
    const auto hits = algo::kmp_search(text, pattern);
    std::cout << hits.size() << ' ' << (hits.empty() ? -1 : hits.front() + 1) << '\n';
}
