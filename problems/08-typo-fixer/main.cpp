// Typo Fixer - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/dp/edit_distance.hpp"

int main() {
    std::string a, b;
    std::cin >> a >> b;
    std::cout << algo::edit_distance(a, b) << '\n';
}
