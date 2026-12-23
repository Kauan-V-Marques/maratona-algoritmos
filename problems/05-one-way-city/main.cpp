// One-Way City - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/graph/scc.hpp"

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
    const auto scc = algo::tarjan_scc(adj);
    std::vector<int> sizes(scc.count, 0);
    for (int c : scc.comp) ++sizes[c];
    std::cout << scc.count << ' ' << *std::max_element(sizes.begin(), sizes.end()) << '\n';
}
