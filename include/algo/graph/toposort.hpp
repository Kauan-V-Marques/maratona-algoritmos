// Topological ordering of a DAG (Kahn's algorithm).
//
// `lexicographic = true` uses a min-heap so the smallest available vertex is
// always emitted first, giving the lexicographically smallest order.
// Complexity: O(V + E) (or O((V + E) log V) when lexicographic).
#pragma once

#include <functional>
#include <optional>
#include <queue>
#include <vector>

namespace algo {

/// Returns an order of all vertices, or nullopt when the graph has a cycle.
inline std::optional<std::vector<int>> topological_sort(const std::vector<std::vector<int>>& adj,
                                                        bool lexicographic = false) {
    const int n = static_cast<int>(adj.size());
    std::vector<int> indeg(n, 0);
    for (const auto& out : adj)
        for (int v : out) ++indeg[v];

    std::priority_queue<int, std::vector<int>, std::greater<>> heap;
    std::queue<int> fifo;
    auto push = [&](int v) { lexicographic ? heap.push(v) : fifo.push(v); };
    auto empty = [&] { return lexicographic ? heap.empty() : fifo.empty(); };
    auto pop = [&] {
        int v;
        if (lexicographic) {
            v = heap.top();
            heap.pop();
        } else {
            v = fifo.front();
            fifo.pop();
        }
        return v;
    };

    for (int v = 0; v < n; ++v)
        if (indeg[v] == 0) push(v);

    std::vector<int> order;
    order.reserve(n);
    while (!empty()) {
        const int u = pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0) push(v);
    }
    if (static_cast<int>(order.size()) != n) return std::nullopt;
    return order;
}

}  // namespace algo
