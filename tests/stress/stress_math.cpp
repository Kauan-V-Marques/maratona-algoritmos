// Number theory vs. trial division, repeated multiplication and Pascal's triangle.
#include "algo/math/combinatorics.hpp"
#include "algo/math/modpow.hpp"
#include "algo/math/sieve.hpp"
#include "stress_common.hpp"

using namespace algo;

namespace {

bool trial_division_prime(int x) {
    if (x < 2) return false;
    for (int d = 2; d * d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

}  // namespace

int main() {
    stress::Runner t;

    // Deterministic exhaustive checks run once.
    t.run("sieve primality 0..100000 vs trial division", [](stress::Rng&) {
        const int n = 100000;
        const Sieve s(n);
        int count = 0;
        for (int x = 0; x <= n; ++x) {
            if (s.is_prime(x) != trial_division_prime(x)) return false;
            count += s.is_prime(x);
        }
        return count == 9592 && static_cast<int>(s.primes().size()) == 9592;
    }, 1);

    t.run("sieve factorize multiplies back", [](stress::Rng& rng) {
        static const Sieve s(1'000'000);
        const int x = rng.range_int(2, 1'000'000);
        long long prod = 1;
        int last = 0;
        for (auto [p, e] : s.factorize(x)) {
            if (!trial_division_prime(p) || p <= last) return false;
            last = p;
            for (int i = 0; i < e; ++i) prod *= p;
        }
        return prod == x;
    });

    t.run("modpow vs repeated multiplication", [](stress::Rng& rng) {
        const std::uint64_t m = static_cast<std::uint64_t>(rng.range(1, 1'000'000'000'000'000'000LL));
        const std::uint64_t a = static_cast<std::uint64_t>(rng.range(0, 4'000'000'000'000'000'000LL));
        const std::uint64_t e = static_cast<std::uint64_t>(rng.range(0, 300));
        std::uint64_t ref = 1 % m;
        for (std::uint64_t i = 0; i < e; ++i) ref = mulmod(ref, a % m, m);
        return modpow(a, e, m) == ref;
    });

    t.run("modinv_prime * a == 1", [](stress::Rng& rng) {
        const std::uint64_t p = 998'244'353ULL;
        const std::uint64_t a = static_cast<std::uint64_t>(rng.range(1, p - 1));
        return mulmod(a, modinv_prime(a, p), p) == 1;
    });

    t.run("binomial vs pascal triangle (several primes)", [](stress::Rng& rng) {
        static const std::uint64_t primes[] = {1'000'000'007ULL, 998'244'353ULL, 1'000'003ULL};
        const std::uint64_t p = primes[rng.range_int(0, 2)];
        const int n = 300;
        std::vector<std::vector<std::uint64_t>> pascal(n + 1, std::vector<std::uint64_t>(n + 1, 0));
        for (int i = 0; i <= n; ++i) {
            pascal[i][0] = 1;
            for (int k = 1; k <= i; ++k) pascal[i][k] = (pascal[i - 1][k - 1] + pascal[i - 1][k]) % p;
        }
        const Binomial b(n, p);
        for (int q = 0; q < 200; ++q) {
            const int nn = rng.range_int(0, n), kk = rng.range_int(-2, n + 2);
            const std::uint64_t ref = (kk < 0 || kk > nn) ? 0 : pascal[nn][kk];
            if (b.choose(nn, kk) != ref) return false;
        }
        return true;
    }, 20);

    return t.finish();
}
