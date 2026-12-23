// Dijkstra's single-source shortest paths with a binary heap.
//
// Requires non-negative edge weights.
// Complexity: O((V + E) log V) time, O(V + E) memory.
#pragma once

#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace algo {

struct WeightedEdge {
    int to;
    std::int64_t w;
};

using WeightedGraph = std::vector<std::vector<WeightedEdge>>;

inline constexpr std::int64_t kInf = std::numeric_limits<std::int64_t>::max() / 4;

/// Returns dist[v] (kInf when unreachable).
inline std::vector<std::int64_t> dijkstra(const WeightedGraph& g, int src) {
    std::vector<std::int64_t> dist(g.size(), kInf);
    using HeapEntry = std::pair<std::int64_t, int>;  // (distance, vertex)
    std::priority_queue<HeapEntry, std::vector<HeapEntry>, std::greater<>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;  // stale entry (lazy deletion)
        for (const auto& [v, w] : g[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

}  // namespace algo
