#include "string/suffix_array_index.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    int q;
    std::cin >> s >> q;
    SuffixArrayIndex index(s);
    while (q--) {
        std::string t;
        std::cin >> t;
        // t で始まる接尾辞は辞書順で連続する。出現位置が重なっても別々に数える。
        auto [l, r] = index.equal_range(t);
        std::cout << r - l << '\n';
    }
}
