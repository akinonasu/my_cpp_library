#include "string/suffix_array.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    // 個数だけなので、辞書順の検索用に累積和を持つ必要はない。
    std::cout << count_distinct_substrings(s) << '\n';
}
