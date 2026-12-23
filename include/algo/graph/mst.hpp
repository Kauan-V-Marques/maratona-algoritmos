// Minimum spanning tree/forest with Kruskal's algorithm.
//
// Complexity: O(E log E) time (sorting), O(V + E) memory.
#pragma once

#include <algorithm>
#include <cstdint>
#include <optional>
#include <vector>

#include "algo/ds/dsu.hpp"

namespace algo {

struct Edge {
    int u;
    int v;
    std::int64_t w;
};

struct MstResult {
    std::int64_t cost = 0;
    std::vector<Edge> edges;
    int components = 0;  // 1 means the graph is connected
};

inline MstResult kruskal(int n, std::vector<Edge> edges) {
    std::sort(edges.begin(), edges.end(),
              [](const Edge& a, const Edge& b) { return a.w < b.w; });
    DSU dsu(n);
    MstResult res;
    for (const Edge& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            res.cost += e.w;
            res.edges.push_back(e);
        }
    }
    res.components = dsu.components();
    return res;
}

/// Cost of the MST, or nullopt if the graph is disconnected.
inline std::optional<std::int64_t> mst_cost(int n, std::vector<Edge> edges) {
    MstResult r = kruskal(n, std::move(edges));
    if (r.components != 1) return std::nullopt;
    return r.cost;
}

}  // namespace algo
