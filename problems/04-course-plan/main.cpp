// Course Plan - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/graph/toposort.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> adj(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        adj[a - 1].push_back(b - 1);
    }
    const auto order = algo::topological_sort(adj, /*lexicographic=*/true);
    if (!order) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (size_t i = 0; i < order->size(); ++i) std::cout << (i ? " " : "") << (*order)[i] + 1;
    std::cout << '\n';
}
