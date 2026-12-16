#include "string/subsequence.hpp"

#include <iostream>
#include <string>

int main() {
    std::string s, t;
    std::cin >> s >> t;

    // 空でない全区間から、t を部分列として含む区間を引く。
    long n = long(s.size());
    std::cout << n * (n + 1) / 2 - count_substrings_containing_subsequence(s, t) << '\n';
}
