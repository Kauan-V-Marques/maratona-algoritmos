// Strongly connected components (iterative Tarjan, no recursion depth limits).
//
// comp[v] is the component index of v. Components are numbered in reverse
// topological order of the condensation (sinks first), as Tarjan emits them.
// Complexity: O(V + E) time and memory.
#pragma once

#include <algorithm>
#include <utility>
#include <vector>

namespace algo {

struct SccResult {
    int count = 0;
    std::vector<int> comp;
};

inline SccResult tarjan_scc(const std::vector<std::vector<int>>& adj) {
    const int n = static_cast<int>(adj.size());
    std::vector<int> index(n, -1), low(n, 0), comp(n, -1);
    std::vector<char> on_stack(n, 0);
    std::vector<int> stack;
    std::vector<std::pair<int, size_t>> call;  // (vertex, next edge position)
    int timer = 0;
    int count = 0;

    for (int s = 0; s < n; ++s) {
        if (index[s] != -1) continue;
        call.push_back({s, 0});
        index[s] = low[s] = timer++;
        stack.push_back(s);
        on_stack[s] = 1;

        while (!call.empty()) {
            auto& [u, pos] = call.back();
            if (pos < adj[u].size()) {
                const int v = adj[u][pos++];
                if (index[v] == -1) {
                    index[v] = low[v] = timer++;
                    stack.push_back(v);
                    on_stack[v] = 1;
                    call.push_back({v, 0});
                } else if (on_stack[v]) {
                    low[u] = std::min(low[u], index[v]);
                }
                continue;
            }
            // All edges of u processed.
            if (low[u] == index[u]) {
                int w;
                do {
                    w = stack.back();
                    stack.pop_back();
                    on_stack[w] = 0;
                    comp[w] = count;
                } while (w != u);
                ++count;
            }
            const int finished = u;
            call.pop_back();
            if (!call.empty()) {
                const int parent = call.back().first;
                low[parent] = std::min(low[parent], low[finished]);
            }
        }
    }
    return {count, std::move(comp)};
}

}  // namespace algo
