// Breadth-first search on unweighted graphs and on 2D grids.
//
// Complexity: O(V + E) time, O(V) memory.
#pragma once

#include <array>
#include <queue>
#include <string>
#include <vector>

namespace algo {

/// Distance (in edges) from `src` to every vertex; -1 when unreachable.
inline std::vector<int> bfs_distances(const std::vector<std::vector<int>>& adj, int src) {
    std::vector<int> dist(adj.size(), -1);
    std::queue<int> q;
    dist[src] = 0;
    q.push(src);
    while (!q.empty()) {
        const int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

/// Shortest 4-neighbour path length on a grid where '#' is a wall.
/// Returns -1 when `to` cannot be reached from `from`.
inline int grid_shortest_path(const std::vector<std::string>& grid, std::pair<int, int> from,
                              std::pair<int, int> to) {
    const int rows = static_cast<int>(grid.size());
    if (rows == 0) return -1;
    const int cols = static_cast<int>(grid[0].size());
    auto blocked = [&](int r, int c) { return grid[r][c] == '#'; };
    if (blocked(from.first, from.second) || blocked(to.first, to.second)) return -1;

    std::vector<int> dist(static_cast<size_t>(rows) * cols, -1);
    auto id = [cols](int r, int c) { return static_cast<size_t>(r) * cols + c; };
    constexpr std::array<int, 4> dr{1, -1, 0, 0};
    constexpr std::array<int, 4> dc{0, 0, 1, -1};

    std::queue<std::pair<int, int>> q;
    dist[id(from.first, from.second)] = 0;
    q.push(from);
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        if (r == to.first && c == to.second) return dist[id(r, c)];
        for (int k = 0; k < 4; ++k) {
            const int nr = r + dr[k];
            const int nc = c + dc[k];
            if (nr < 0 || nc < 0 || nr >= rows || nc >= cols || blocked(nr, nc)) continue;
            if (dist[id(nr, nc)] != -1) continue;
            dist[id(nr, nc)] = dist[id(r, c)] + 1;
            q.push({nr, nc});
        }
    }
    return -1;
}

}  // namespace algo
