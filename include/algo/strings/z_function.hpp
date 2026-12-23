// Z-function: z[i] = length of the longest common prefix of s and s[i..].
// By convention z[0] = |s|.
//
// Complexity: O(n) time and memory.
#pragma once

#include <algorithm>
#include <string>
#include <vector>

namespace algo {

inline std::vector<int> z_function(const std::string& s) {
    const int n = static_cast<int>(s.size());
    std::vector<int> z(n, 0);
    if (n == 0) return z;
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i < r) z[i] = std::min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}

/// Smallest p such that s is a repetition of its first p characters
/// (p divides |s|). Returns |s| when s is not periodic.
inline int smallest_period(const std::string& s) {
    const int n = static_cast<int>(s.size());
    const std::vector<int> z = z_function(s);
    for (int p = 1; p < n; ++p)
        if (n % p == 0 && z[p] == n - p) return p;
    return n;
}

}  // namespace algo
