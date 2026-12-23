// Graph algorithms vs. brute force references.
#include <algorithm>
#include <numeric>
#include <set>

#include "algo/graph/bfs.hpp"
#include "algo/graph/dijkstra.hpp"
#include "algo/graph/mst.hpp"
#include "algo/graph/scc.hpp"
#include "algo/graph/toposort.hpp"
#include "stress_common.hpp"

using namespace algo;

namespace {

std::vector<std::vector<int>> random_digraph(stress::Rng& rng, int n, int m) {
    std::vector<std::vector<int>> adj(n);
    for (int i = 0; i < m; ++i) adj[rng.range_int(0, n - 1)].push_back(rng.range_int(0, n - 1));
    return adj;
}

// Floyd-Warshall reachability (reference for SCC).
std::vector<std::vector<char>> closure(const std::vector<std::vector<int>>& adj) {
    const int n = static_cast<int>(adj.size());
    std::vector<std::vector<char>> r(n, std::vector<char>(n, 0));
    for (int u = 0; u < n; ++u) {
        r[u][u] = 1;
        for (int v : adj[u]) r[u][v] = 1;
    }
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (r[i][k] && r[k][j]) r[i][j] = 1;
    return r;
}

}  // namespace

int main() {
    stress::Runner t;

    t.run("bfs_distances vs bellman-ford(unit)", [](stress::Rng& rng) {
        const int n = rng.range_int(1, 12);
        auto adj = random_digraph(rng, n, rng.range_int(0, 30));
        const auto got = bfs_distances(adj, 0);
        std::vector<int> ref(n, -1);
        ref[0] = 0;
        for (int it = 0; it < n; ++it)
            for (int u = 0; u < n; ++u)
                if (ref[u] != -1)
                    for (int v : adj[u])
                        if (ref[v] == -1 || ref[u] + 1 < ref[v]) ref[v] = ref[u] + 1;
        return got == ref;
    });

    t.run("grid_shortest_path vs graph bfs", [](stress::Rng& rng) {
        const int r = rng.range_int(1, 7), c = rng.range_int(1, 7);
        std::vector<std::string> g(r, std::string(c, '.'));
        for (auto& row : g)
            for (char& ch : row)
                if (rng.range(0, 99) < 30) ch = '#';
        std::pair<int, int> a{rng.range_int(0, r - 1), rng.range_int(0, c - 1)};
        std::pair<int, int> b{rng.range_int(0, r - 1), rng.range_int(0, c - 1)};
        g[a.first][a.second] = '.';
        if (rng.range(0, 3)) g[b.first][b.second] = '.';
        std::vector<std::vector<int>> adj(r * c);
        for (int i = 0; i < r; ++i)
            for (int j = 0; j < c; ++j) {
                if (g[i][j] == '#') continue;
                if (i + 1 < r && g[i + 1][j] != '#') {
                    adj[i * c + j].push_back((i + 1) * c + j);
                    adj[(i + 1) * c + j].push_back(i * c + j);
                }
                if (j + 1 < c && g[i][j + 1] != '#') {
                    adj[i * c + j].push_back(i * c + j + 1);
                    adj[i * c + j + 1].push_back(i * c + j);
                }
            }
        int ref = g[b.first][b.second] == '#' ? -1
                                               : bfs_distances(adj, a.first * c + a.second)[b.first * c + b.second];
        return grid_shortest_path(g, a, b) == ref;
    });

    t.run("dijkstra vs bellman-ford", [](stress::Rng& rng) {
        const int n = rng.range_int(1, 10);
        const int m = rng.range_int(0, 30);
        WeightedGraph g(n);
        std::vector<std::tuple<int, int, long long>> es;
        for (int i = 0; i < m; ++i) {
            int u = rng.range_int(0, n - 1), v = rng.range_int(0, n - 1);
            long long w = rng.range(0, 20);
            g[u].push_back({v, w});
            es.emplace_back(u, v, w);
        }
        std::vector<std::int64_t> ref(n, kInf);
        ref[0] = 0;
        for (int it = 0; it < n; ++it)
            for (auto [u, v, w] : es)
                if (ref[u] != kInf && ref[u] + w < ref[v]) ref[v] = ref[u] + w;
        return dijkstra(g, 0) == ref;
    });

    t.run("kruskal vs subset enumeration", [](stress::Rng& rng) {
        const int n = rng.range_int(1, 6);
        const int m = rng.range_int(0, 9);
        std::vector<Edge> edges(m);
        for (auto& e : edges) e = {rng.range_int(0, n - 1), rng.range_int(0, n - 1), rng.range(1, 15)};
        // Brute force: cheapest subset of n-1 edges that connects all vertices.
        std::optional<std::int64_t> best;
        for (int mask = 0; mask < (1 << m); ++mask) {
            if (__builtin_popcount(mask) != n - 1) continue;
            DSU d(n);
            std::int64_t cost = 0;
            for (int i = 0; i < m; ++i)
                if (mask >> i & 1) {
                    d.unite(edges[i].u, edges[i].v);
                    cost += edges[i].w;
                }
            if (d.components() == 1 && (!best || cost < *best)) best = cost;
        }
        return mst_cost(n, edges) == best;
    });

    t.run("topological_sort validity + lexicographic minimality", [](stress::Rng& rng) {
        const int n = rng.range_int(1, 6);
        auto adj = random_digraph(rng, n, rng.range_int(0, 8));
        std::vector<int> perm(n);
        std::iota(perm.begin(), perm.end(), 0);
        std::optional<std::vector<int>> ref;  // first valid permutation = lexicographically smallest
        do {
            std::vector<int> pos(n);
            for (int i = 0; i < n; ++i) pos[perm[i]] = i;
            bool ok = true;
            for (int u = 0; u < n && ok; ++u)
                for (int v : adj[u])
                    if (pos[u] >= pos[v]) ok = false;
            if (ok) {
                ref = perm;
                break;
            }
        } while (std::next_permutation(perm.begin(), perm.end()));
        const auto lex = topological_sort(adj, true);
        const auto any = topological_sort(adj, false);
        if (lex != ref) return false;
        if (any.has_value() != ref.has_value()) return false;
        if (any) {  // FIFO order must also respect every edge
            std::vector<int> pos(n);
            for (int i = 0; i < n; ++i) pos[(*any)[i]] = i;
            for (int u = 0; u < n; ++u)
                for (int v : adj[u])
                    if (pos[u] >= pos[v]) return false;
        }
        return true;
    });

    t.run("tarjan_scc vs transitive closure", [](stress::Rng& rng) {
        const int n = rng.range_int(1, 10);
        auto adj = random_digraph(rng, n, rng.range_int(0, 25));
        const auto scc = tarjan_scc(adj);
        const auto r = closure(adj);
        std::set<int> ids(scc.comp.begin(), scc.comp.end());
        if (static_cast<int>(ids.size()) != scc.count) return false;
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v) {
                const bool same = r[u][v] && r[v][u];
                if (same != (scc.comp[u] == scc.comp[v])) return false;
                // Reverse topological numbering: an edge between components goes to a smaller id.
                if (r[u][v] && !same && scc.comp[u] < scc.comp[v]) return false;
            }
        return true;
    });

    t.run("tarjan_scc deep path (no stack overflow)", [](stress::Rng&) {
        const int n = 200000;
        std::vector<std::vector<int>> adj(n);
        for (int i = 0; i + 1 < n; ++i) adj[i].push_back(i + 1);
        adj[n - 1].push_back(0);
        const auto scc = tarjan_scc(adj);
        return scc.count == 1;
    }, /*iters=*/1);

    return t.finish();
}
