// Robot Parts - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/dp/knapsack.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, cap;
    std::cin >> n >> cap;
    std::vector<algo::Item> items(n);
    for (auto& it : items) std::cin >> it.weight >> it.value;
    std::cout << algo::knapsack_01(items, cap) << '\n';
}
