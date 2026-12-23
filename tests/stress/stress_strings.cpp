// String algorithms vs. naive O(n*m) / O(n^2) references.
#include "algo/strings/kmp.hpp"
#include "algo/strings/z_function.hpp"
#include "stress_common.hpp"

using namespace algo;

int main() {
    stress::Runner t;

    t.run("prefix_function vs naive", [](stress::Rng& rng) {
        const std::string s = rng.word(rng.range_int(0, 30), 'b');
        const auto pi = prefix_function(s);
        for (size_t i = 0; i < s.size(); ++i) {
            int ref = 0;
            for (size_t k = 1; k <= i; ++k)
                if (s.compare(0, k, s, i + 1 - k, k) == 0) ref = static_cast<int>(k);
            if (pi[i] != ref) return false;
        }
        return true;
    });

    t.run("kmp_search vs std::string::find loop", [](stress::Rng& rng) {
        const std::string text = rng.word(rng.range_int(0, 60), 'b');
        const std::string pat = rng.word(rng.range_int(1, 5), 'b');
        std::vector<int> ref;
        for (size_t p = text.find(pat); p != std::string::npos; p = text.find(pat, p + 1))
            ref.push_back(static_cast<int>(p));
        return kmp_search(text, pat) == ref;
    });

    t.run("z_function vs naive", [](stress::Rng& rng) {
        const std::string s = rng.word(rng.range_int(0, 40), 'c');
        const auto z = z_function(s);
        for (size_t i = 0; i < s.size(); ++i) {
            size_t k = 0;
            while (i + k < s.size() && s[k] == s[i + k]) ++k;
            if (z[i] != static_cast<int>(k)) return false;
        }
        return true;
    });

    t.run("smallest_period vs naive", [](stress::Rng& rng) {
        // Build periodic strings often so the interesting branch is exercised.
        const std::string block = rng.word(rng.range_int(1, 4), 'b');
        std::string s;
        const int reps = rng.range_int(1, 6);
        for (int i = 0; i < reps; ++i) s += block;
        if (rng.range(0, 3) == 0) s += rng.word(1, 'b');
        const int n = static_cast<int>(s.size());
        int ref = n;
        for (int p = 1; p <= n; ++p) {
            if (n % p) continue;
            bool ok = true;
            for (int i = p; i < n && ok; ++i) ok = s[i] == s[i - p];
            if (ok) {
                ref = p;
                break;
            }
        }
        return smallest_period(s) == ref;
    });

    return t.finish();
}
