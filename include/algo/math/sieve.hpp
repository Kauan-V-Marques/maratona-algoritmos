// Linear sieve (Euler): primes up to n and the smallest prime factor of every
// integer, which also enables O(log x) factorization.
//
// Complexity: O(n) time, O(n) memory.
#pragma once

#include <utility>
#include <vector>

namespace algo {

class Sieve {
public:
    explicit Sieve(int n) : spf_(n + 1, 0) {
        for (int i = 2; i <= n; ++i) {
            if (spf_[i] == 0) {
                spf_[i] = i;
                primes_.push_back(i);
            }
            for (int p : primes_) {
                const long long composite = 1LL * p * i;
                if (p > spf_[i] || composite > n) break;
                spf_[composite] = p;
            }
        }
    }

    bool is_prime(int x) const { return x >= 2 && spf_[x] == x; }
    int smallest_factor(int x) const { return spf_[x]; }
    const std::vector<int>& primes() const { return primes_; }

    /// Prime factorization as (prime, exponent) pairs in increasing order.
    std::vector<std::pair<int, int>> factorize(int x) const {
        std::vector<std::pair<int, int>> f;
        while (x > 1) {
            const int p = spf_[x];
            int e = 0;
            while (x % p == 0) {
                x /= p;
                ++e;
            }
            f.push_back({p, e});
        }
        return f;
    }

private:
    std::vector<int> spf_;
    std::vector<int> primes_;
};

}  // namespace algo
