// Delivery Routes - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/graph/dijkstra.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    algo::WeightedGraph g(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long t;
        std::cin >> a >> b >> t;
        g[a - 1].push_back({b - 1, t});
    }
    const auto dist = algo::dijkstra(g, 0);
    for (int v = 0; v < n; ++v) {
        if (v) std::cout << ' ';
        std::cout << (dist[v] == algo::kInf ? -1 : dist[v]);
    }
    std::cout << '\n';
}
