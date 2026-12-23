// LED Pattern - see statement.md
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "algo/strings/z_function.hpp"

int main() {
    std::string s;
    std::cin >> s;
    std::cout << algo::smallest_period(s) << '\n';
}
