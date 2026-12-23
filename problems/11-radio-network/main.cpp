// Radio Network - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/ds/dsu.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    algo::DSU dsu(n);
    while (q--) {
        char op;
        int a, b;
        std::cin >> op >> a >> b;
        if (op == 'L')
            dsu.unite(a - 1, b - 1);
        else
            std::cout << (dsu.same(a - 1, b - 1) ? "YES " : "NO ") << dsu.components() << '\n';
    }
}
