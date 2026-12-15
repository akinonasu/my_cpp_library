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
    Trie<> trie;
    for (auto& s : names) {
        std::cin >> s;
        trie.insert(s);
    }

    const mint half = mint(1) / 2;
    for (const auto& s : names) {
        // 真の接頭辞は必ず先、s を真の接頭辞にもつ名前は必ず後になる。
        int v = 0, before = 0;
        for (char c : s) {
            before += trie.nodes[v].exist_count;
            v = trie.nodes[v].next[c - 'a'];
        }
        int after = trie.nodes[v].subtree_count - 1;
        // 残りは最初に異なる文字の順序で決まり、確率 1/2 で先になる。
        int undecided = n - 1 - before - after;
        std::cout << 1 + before + half * undecided << '\n';
    }
}
