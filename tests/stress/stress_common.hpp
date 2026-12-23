// Minimal randomized stress-test harness: every test compares a fast
// implementation against a brute-force reference on many small random inputs.
//
// Environment variables:
//   STRESS_SEED   fixed seed (default: 20261223) - printed on failure to reproduce
//   STRESS_ITERS  iterations per check (default: 500)
#pragma once

#include <cstdint>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace stress {

inline std::uint64_t seed() {
    const char* s = std::getenv("STRESS_SEED");
    return s ? std::strtoull(s, nullptr, 10) : 20261223ULL;
}

inline int iterations() {
    const char* s = std::getenv("STRESS_ITERS");
    return s ? std::atoi(s) : 500;
}

class Rng {
public:
    explicit Rng(std::uint64_t s) : gen_(s) {}
    long long range(long long lo, long long hi) {  // inclusive
        return std::uniform_int_distribution<long long>(lo, hi)(gen_);
    }
    int range_int(int lo, int hi) { return static_cast<int>(range(lo, hi)); }
    std::string word(int len, char max_char = 'c') {
        std::string s(len, 'a');
        for (char& c : s) c = static_cast<char>('a' + range(0, max_char - 'a'));
        return s;
    }

private:
    std::mt19937_64 gen_;
};

struct Runner {
    int failures = 0;
    int checks = 0;

    void run(const std::string& name, const std::function<bool(Rng&)>& one_case, int iters = -1) {
        Rng rng(seed() ^ std::hash<std::string>{}(name));
        const int n = iters > 0 ? iters : iterations();
        for (int i = 0; i < n; ++i) {
            ++checks;
            if (!one_case(rng)) {
                ++failures;
                std::cerr << "[FAIL] " << name << " iteration " << i << " (STRESS_SEED=" << seed()
                          << ")\n";
                return;
            }
        }
        std::cout << "[ OK ] " << name << " (" << n << " random cases)\n";
    }

    int finish() const {
        std::cout << (failures ? "FAILED" : "PASSED") << ": " << checks << " cases, " << failures
                  << " failing check(s)\n";
        return failures ? EXIT_FAILURE : EXIT_SUCCESS;
    }
};

}  // namespace stress
