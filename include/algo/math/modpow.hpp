// Modular arithmetic helpers: binary exponentiation and modular inverse.
//
// mulmod uses unsigned __int128 so any 64-bit modulus is safe.
// Complexity: O(log exp) multiplications.
#pragma once

#include <cstdint>

namespace algo {

// __extension__ keeps -Wpedantic quiet: __int128 is a GCC/Clang extension.
__extension__ using u128 = unsigned __int128;

inline std::uint64_t mulmod(std::uint64_t a, std::uint64_t b, std::uint64_t m) {
    return static_cast<std::uint64_t>(static_cast<u128>(a) * b % m);
}

/// base^exp mod m (m >= 1). By convention 0^0 = 1 (mod m).
inline std::uint64_t modpow(std::uint64_t base, std::uint64_t exp, std::uint64_t m) {
    std::uint64_t result = 1 % m;
    base %= m;
    while (exp > 0) {
        if (exp & 1) result = mulmod(result, base, m);
        base = mulmod(base, base, m);
        exp >>= 1;
    }
    return result;
}

/// Inverse of a modulo a prime p via Fermat's little theorem (a not divisible by p).
inline std::uint64_t modinv_prime(std::uint64_t a, std::uint64_t p) { return modpow(a, p - 2, p); }

}  // namespace algo
