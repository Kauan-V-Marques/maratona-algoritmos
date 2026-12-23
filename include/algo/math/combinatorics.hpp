// Binomial coefficients modulo a prime using precomputed factorials.
//
// Complexity: O(n) precomputation (one modular inverse), O(1) per query.
#pragma once

#include <cstdint>
#include <vector>

#include "algo/math/modpow.hpp"

namespace algo {

class Binomial {
public:
    static constexpr std::uint64_t kDefaultMod = 1'000'000'007ULL;

    explicit Binomial(int max_n, std::uint64_t prime_mod = kDefaultMod)
        : mod_(prime_mod), fact_(max_n + 1), inv_fact_(max_n + 1) {
        fact_[0] = 1;
        for (int i = 1; i <= max_n; ++i) fact_[i] = mulmod(fact_[i - 1], static_cast<std::uint64_t>(i), mod_);
        inv_fact_[max_n] = modinv_prime(fact_[max_n], mod_);
        for (int i = max_n; i > 0; --i) inv_fact_[i - 1] = mulmod(inv_fact_[i], static_cast<std::uint64_t>(i), mod_);
    }

    /// C(n, k) mod p; 0 when k < 0 or k > n. Requires n <= max_n < p.
    std::uint64_t choose(int n, int k) const {
        if (k < 0 || k > n || n < 0) return 0;
        return mulmod(mulmod(fact_[n], inv_fact_[k], mod_), inv_fact_[n - k], mod_);
    }

    std::uint64_t factorial(int n) const { return fact_[n]; }

private:
    std::uint64_t mod_;
    std::vector<std::uint64_t> fact_;
    std::vector<std::uint64_t> inv_fact_;
};

}  // namespace algo
