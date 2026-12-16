#include "string/distinct_substring_index.hpp"

#include <iostream>
#include <string>

int main() {
    std::string s;
    int k;
    std::cin >> s >> k;

    // kth は重複を除いた辞書順で 0 始まり。返り値は元の文字列の区間 [l, r)。
    auto [l, r] = DistinctSubstringIndex(s).kth(k - 1);
    std::cout << s.substr(l, r - l) << '\n';
}
