#include "math/modint.hpp"
#include "string/trie.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<std::string> names(n);
    for (auto& s : names) std::cin >> s;
    Trie<> trie(names);

    const mint half = mint(1) / 2;
    for (const auto& s : names) {
        // 真の接頭辞は必ず先、s を真の接頭辞にもつ名前は必ず後になる。
        int before = trie.count_prefixes_of(s) - 1;
        int after = trie.count_prefix(s) - 1;
        // 残りは最初に異なる文字の順序で決まり、確率 1/2 で先になる。
        int undecided = n - 1 - before - after;
        std::cout << 1 + before + half * undecided << '\n';
    }
}
