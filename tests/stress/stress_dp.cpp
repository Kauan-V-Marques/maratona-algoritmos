// Dynamic programming vs. exhaustive search.
#include <algorithm>
#include <functional>

#include "algo/dp/edit_distance.hpp"
#include "algo/dp/knapsack.hpp"
#include "algo/dp/lis.hpp"
#include "stress_common.hpp"

using namespace algo;

namespace {

int brute_edit(const std::string& a, const std::string& b, size_t i, size_t j) {
    if (i == a.size()) return static_cast<int>(b.size() - j);
    if (j == b.size()) return static_cast<int>(a.size() - i);
    if (a[i] == b[j]) return brute_edit(a, b, i + 1, j + 1);
    return 1 + std::min({brute_edit(a, b, i + 1, j), brute_edit(a, b, i, j + 1),
                         brute_edit(a, b, i + 1, j + 1)});
}

}  // namespace

int main() {
    stress::Runner t;

    t.run("knapsack_01 vs subset enumeration", [](stress::Rng& rng) {
        const int n = rng.range_int(0, 12);
        const int cap = rng.range_int(0, 40);
        std::vector<Item> items(n);
        for (auto& it : items) it = {rng.range_int(1, 15), rng.range(0, 100)};
        std::int64_t best = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            int w = 0;
            std::int64_t v = 0;
            for (int i = 0; i < n; ++i)
                if (mask >> i & 1) {
                    w += items[i].weight;
                    v += items[i].value;
                }
            if (w <= cap) best = std::max(best, v);
        }
        return knapsack_01(items, cap) == best;
    });

    t.run("lis_length (strict and non-strict) vs subset enumeration", [](stress::Rng& rng) {
        const int n = rng.range_int(0, 14);
        std::vector<std::int64_t> a(n);
        for (auto& x : a) x = rng.range(-5, 5);  // small range -> many duplicates
        int strict = 0, loose = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            std::vector<std::int64_t> sub;
            for (int i = 0; i < n; ++i)
                if (mask >> i & 1) sub.push_back(a[i]);
            bool inc = true, nondec = true;
            for (size_t i = 1; i < sub.size(); ++i) {
                inc &= sub[i - 1] < sub[i];
                nondec &= sub[i - 1] <= sub[i];
            }
            const int len = static_cast<int>(sub.size());
            if (inc) strict = std::max(strict, len);
            if (nondec) loose = std::max(loose, len);
        }
        return lis_length(a, true) == strict && lis_length(a, false) == loose;
    });

    t.run("edit_distance vs exponential recursion", [](stress::Rng& rng) {
        const std::string a = rng.word(rng.range_int(0, 7));
        const std::string b = rng.word(rng.range_int(0, 7));
        const int got = edit_distance(a, b);
        return got == brute_edit(a, b, 0, 0) && got == edit_distance(b, a);
    });

    return t.finish();
}
