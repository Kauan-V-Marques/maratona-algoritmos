// Levenshtein edit distance (insert, delete, substitute; unit costs).
//
// Complexity: O(|a| * |b|) time, O(min(|a|, |b|)) memory (two rows).
#pragma once

#include <algorithm>
#include <numeric>
#include <string>
#include <vector>

namespace algo {

inline int edit_distance(const std::string& a, const std::string& b) {
    const std::string& s = a.size() >= b.size() ? a : b;  // longer
    const std::string& t = a.size() >= b.size() ? b : a;  // shorter -> row size
    std::vector<int> prev(t.size() + 1), cur(t.size() + 1);
    std::iota(prev.begin(), prev.end(), 0);
    for (size_t i = 1; i <= s.size(); ++i) {
        cur[0] = static_cast<int>(i);
        for (size_t j = 1; j <= t.size(); ++j) {
            const int subst = prev[j - 1] + (s[i - 1] != t[j - 1]);
            cur[j] = std::min({prev[j] + 1, cur[j - 1] + 1, subst});
        }
        std::swap(prev, cur);
    }
    return prev[t.size()];
}

}  // namespace algo
