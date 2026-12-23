// Campus Fiber - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/graph/mst.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<algo::Edge> edges(m);
    for (auto& e : edges) {
        std::cin >> e.u >> e.v >> e.w;
        --e.u;
        --e.v;
    }
    const auto cost = algo::mst_cost(n, std::move(edges));
    if (cost)
        std::cout << *cost << '\n';
    else
        std::cout << "IMPOSSIBLE\n";
}
