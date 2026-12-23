// Micro-benchmarks at contest-sized inputs. Prints a Markdown table.
//
// Usage: ./bench [scale]   (scale 1.0 = sizes shown in the table; CI uses 1.0)
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "algo/dp/edit_distance.hpp"
#include "algo/dp/knapsack.hpp"
#include "algo/dp/lis.hpp"
#include "algo/ds/dsu.hpp"
#include "algo/ds/fenwick.hpp"
#include "algo/ds/segment_tree.hpp"
#include "algo/graph/dijkstra.hpp"
#include "algo/graph/mst.hpp"
#include "algo/graph/scc.hpp"
#include "algo/graph/toposort.hpp"
#include "algo/math/combinatorics.hpp"
#include "algo/math/sieve.hpp"
#include "algo/strings/kmp.hpp"
#include "algo/strings/z_function.hpp"

namespace {

volatile std::int64_t g_sink = 0;  // keeps results observable so they are not optimized away

void bench(const std::string& name, const std::string& size, const std::function<std::int64_t()>& fn) {
    const auto t0 = std::chrono::steady_clock::now();
    g_sink = g_sink + fn();
    const auto t1 = std::chrono::steady_clock::now();
    const double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    std::cout << "| " << std::left << std::setw(26) << name << " | " << std::setw(22) << size << " | "
              << std::right << std::setw(9) << std::fixed << std::setprecision(1) << ms << " |\n";
}

}  // namespace

int main(int argc, char** argv) {
    const double scale = argc > 1 ? std::atof(argv[1]) : 1.0;
    auto sz = [scale](int base) { return std::max(1, static_cast<int>(base * scale)); };
    std::mt19937_64 rng(42);

    std::cout << "| Algorithm                  | Input                  | Time (ms) |\n"
              << "|----------------------------|------------------------|-----------|\n";

    {
        const int n = sz(200000), m = sz(1000000);
        algo::WeightedGraph g(n);
        for (int i = 0; i < m; ++i)
            g[rng() % n].push_back({static_cast<int>(rng() % n), static_cast<std::int64_t>(rng() % 1000000)});
        bench("Dijkstra", "V=" + std::to_string(n) + " E=" + std::to_string(m),
              [&] { return algo::dijkstra(g, 0)[n - 1]; });
    }
    {
        const int n = sz(200000), m = sz(1000000);
        std::vector<algo::Edge> e(m);
        for (auto& x : e)
            x = {static_cast<int>(rng() % n), static_cast<int>(rng() % n), static_cast<std::int64_t>(rng() % 1000000)};
        bench("Kruskal MST", "V=" + std::to_string(n) + " E=" + std::to_string(m),
              [&] { return algo::kruskal(n, e).cost; });
    }
    {
        const int n = sz(500000), m = sz(1000000);
        std::vector<std::vector<int>> dag(n), any(n);
        for (int i = 0; i < m; ++i) {
            int a = static_cast<int>(rng() % n), b = static_cast<int>(rng() % n);
            any[a].push_back(b);
            if (a > b) std::swap(a, b);
            if (a != b) dag[a].push_back(b);
        }
        bench("Topological sort (lex)", "V=" + std::to_string(n) + " E=" + std::to_string(m),
              [&] { return static_cast<std::int64_t>(algo::topological_sort(dag, true)->size()); });
        bench("Tarjan SCC", "V=" + std::to_string(n) + " E=" + std::to_string(m),
              [&] { return static_cast<std::int64_t>(algo::tarjan_scc(any).count); });
    }
    {
        std::vector<algo::Item> items(sz(1000));
        for (auto& it : items) it = {static_cast<int>(rng() % 1000 + 1), static_cast<std::int64_t>(rng() % 1000000)};
        bench("0/1 knapsack", "N=" + std::to_string(items.size()) + " W=100000",
              [&] { return algo::knapsack_01(items, 100000); });
    }
    {
        std::vector<std::int64_t> a(sz(1000000));
        for (auto& x : a) x = static_cast<std::int64_t>(rng() % 1000000000);
        bench("LIS", "N=" + std::to_string(a.size()), [&] { return algo::lis_length(a); });
    }
    {
        std::string a(sz(5000), 'a'), b(sz(5000), 'a');
        for (auto& c : a) c = static_cast<char>('a' + rng() % 4);
        for (auto& c : b) c = static_cast<char>('a' + rng() % 4);
        bench("Edit distance", std::to_string(a.size()) + " x " + std::to_string(b.size()),
              [&] { return algo::edit_distance(a, b); });
    }
    {
        const int n = sz(1000000), q = sz(1000000);
        std::vector<std::int64_t> a(n);
        for (auto& x : a) x = static_cast<std::int64_t>(rng() % 1000000000);
        bench("Segment tree (min)", "N=" + std::to_string(n) + " Q=" + std::to_string(q), [&] {
            auto st = algo::make_min_tree(a);
            std::int64_t acc = 0;
            for (int i = 0; i < q; ++i) {
                int l = static_cast<int>(rng() % n), r = static_cast<int>(rng() % n);
                if (l > r) std::swap(l, r);
                if (i & 1) st.set(l, static_cast<std::int64_t>(rng() % 1000)); else acc += st.query(l, r + 1);
            }
            return acc;
        });
        bench("Fenwick tree", "N=" + std::to_string(n) + " Q=" + std::to_string(q), [&] {
            algo::Fenwick fw(a);
            std::int64_t acc = 0;
            for (int i = 0; i < q; ++i) {
                int l = static_cast<int>(rng() % n), r = static_cast<int>(rng() % n);
                if (l > r) std::swap(l, r);
                if (i & 1) fw.add(l, 1); else acc += fw.range(l, r + 1);
            }
            return acc;
        });
        bench("DSU", "N=" + std::to_string(n) + " ops=" + std::to_string(q), [&] {
            algo::DSU d(n);
            for (int i = 0; i < q; ++i) d.unite(static_cast<int>(rng() % n), static_cast<int>(rng() % n));
            return static_cast<std::int64_t>(d.components());
        });
    }
    {
        std::string text(sz(10000000), 'a');
        for (auto& c : text) c = static_cast<char>('a' + rng() % 2);
        bench("KMP search", "T=" + std::to_string(text.size()) + " P=8",
              [&] { return static_cast<std::int64_t>(algo::kmp_search(text, "abbabaab").size()); });
        bench("Z-function", "S=" + std::to_string(text.size()),
              [&] { return static_cast<std::int64_t>(algo::z_function(text)[1]); });
    }
    bench("Linear sieve", "n=" + std::to_string(sz(10000000)),
          [&] { return static_cast<std::int64_t>(algo::Sieve(sz(10000000)).primes().size()); });
    bench("Binomial precompute", "n=" + std::to_string(sz(1000000)),
          [&] { return static_cast<std::int64_t>(algo::Binomial(sz(1000000)).choose(sz(1000000), sz(500000))); });
    return 0;
}
