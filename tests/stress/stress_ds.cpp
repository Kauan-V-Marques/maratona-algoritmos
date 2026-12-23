// Data structures vs. naive arrays / graph search.
#include <algorithm>
#include <numeric>
#include <string>

#include "algo/ds/dsu.hpp"
#include "algo/ds/fenwick.hpp"
#include "algo/ds/segment_tree.hpp"
#include "algo/graph/bfs.hpp"
#include "stress_common.hpp"

using namespace algo;

namespace {

// Non-commutative operation: string concatenation checks left/right order.
struct Concat {
    std::string operator()(const std::string& a, const std::string& b) const { return a + b; }
};

}  // namespace

int main() {
    stress::Runner t;

    t.run("min segment tree vs naive array", [](stress::Rng& rng) {
        const int n = rng.range_int(1, 40);
        std::vector<std::int64_t> a(n);
        for (auto& x : a) x = rng.range(-100, 100);
        auto st = make_min_tree(a);
        for (int op = 0; op < 60; ++op) {
            if (rng.range(0, 1)) {
                const int i = rng.range_int(0, n - 1);
                a[i] = rng.range(-100, 100);
                st.set(i, a[i]);
            } else {
                int l = rng.range_int(0, n - 1), r = rng.range_int(0, n - 1);
                if (l > r) std::swap(l, r);
                ++r;
                if (st.query(l, r) != *std::min_element(a.begin() + l, a.begin() + r)) return false;
            }
        }
        return true;
    });

    t.run("segment tree keeps order for non-commutative op", [](stress::Rng& rng) {
        const int n = rng.range_int(1, 25);
        std::vector<std::string> a(n);
        for (auto& s : a) s = rng.word(1, 'z');
        SegmentTree<std::string, Concat> st(a, "");
        for (int op = 0; op < 40; ++op) {
            int l = rng.range_int(0, n), r = rng.range_int(0, n);
            if (l > r) std::swap(l, r);
            std::string ref;
            for (int i = l; i < r; ++i) ref += a[i];
            if (st.query(l, r) != ref) return false;
            const int i = rng.range_int(0, n - 1);
            a[i] = rng.word(1, 'z');
            st.set(i, a[i]);
        }
        return true;
    });

    t.run("fenwick vs naive prefix sums", [](stress::Rng& rng) {
        const int n = rng.range_int(1, 50);
        std::vector<std::int64_t> a(n);
        for (auto& x : a) x = rng.range(-1000, 1000);
        Fenwick built(a);  // O(n) constructor
        Fenwick incremental(n);
        for (int i = 0; i < n; ++i) incremental.add(i, a[i]);
        for (int op = 0; op < 60; ++op) {
            if (rng.range(0, 1)) {
                const int i = rng.range_int(0, n - 1);
                const std::int64_t d = rng.range(-1000, 1000);
                a[i] += d;
                built.add(i, d);
                incremental.add(i, d);
            } else {
                int l = rng.range_int(0, n), r = rng.range_int(0, n);
                if (l > r) std::swap(l, r);
                const std::int64_t ref = std::accumulate(a.begin() + l, a.begin() + r, std::int64_t{0});
                if (built.range(l, r) != ref || incremental.range(l, r) != ref) return false;
            }
        }
        return true;
    });

    t.run("dsu vs bfs connectivity", [](stress::Rng& rng) {
        const int n = rng.range_int(1, 20);
        DSU dsu(n);
        std::vector<std::vector<int>> adj(n);
        for (int op = 0; op < 40; ++op) {
            const int a = rng.range_int(0, n - 1), b = rng.range_int(0, n - 1);
            if (rng.range(0, 1)) {
                dsu.unite(a, b);
                adj[a].push_back(b);
                adj[b].push_back(a);
            } else {
                const auto d = bfs_distances(adj, a);
                if (dsu.same(a, b) != (d[b] != -1)) return false;
                if (dsu.size_of(a) != std::count_if(d.begin(), d.end(), [](int x) { return x != -1; }))
                    return false;
            }
        }
        // Component count vs number of BFS roots.
        std::vector<char> seen(n, 0);
        int comps = 0;
        for (int v = 0; v < n; ++v) {
            if (seen[v]) continue;
            ++comps;
            const auto d = bfs_distances(adj, v);
            for (int u = 0; u < n; ++u)
                if (d[u] != -1) seen[u] = 1;
        }
        return comps == dsu.components();
    });

    return t.finish();
}
