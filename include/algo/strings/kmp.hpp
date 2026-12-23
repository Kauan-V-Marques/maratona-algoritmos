// Knuth-Morris-Pratt: prefix function and pattern search.
//
// pi[i] = length of the longest proper prefix of s[0..i] that is also a suffix.
// Complexity: O(|text| + |pattern|) time, O(|pattern|) memory.
#pragma once

#include <string>
#include <vector>

namespace algo {

inline std::vector<int> prefix_function(const std::string& s) {
    std::vector<int> pi(s.size(), 0);
    for (size_t i = 1; i < s.size(); ++i) {
        int k = pi[i - 1];
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];
        if (s[i] == s[k]) ++k;
        pi[i] = k;
    }
    return pi;
}

/// Start positions of all (possibly overlapping) occurrences of pattern in text.
inline std::vector<int> kmp_search(const std::string& text, const std::string& pattern) {
    std::vector<int> hits;
    if (pattern.empty()) return hits;
    const std::vector<int> pi = prefix_function(pattern);
    int k = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        while (k > 0 && text[i] != pattern[k]) k = pi[k - 1];
        if (text[i] == pattern[k]) ++k;
        if (k == static_cast<int>(pattern.size())) {
            hits.push_back(static_cast<int>(i) - k + 1);
            k = pi[k - 1];
        }
    }
    return hits;
}

}  // namespace algo
