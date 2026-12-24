#include "data_structure/binary_trie.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    BinaryTrie<27> warriors;  // 値は 10^8 以下。
    while (q--) {
        int type, p;
        std::cin >> type >> p;
        if (type == 1) {
            warriors.insert(p);
        } else if (type == 2) {
            warriors.erase(p);
        } else {
            int l;
            std::cin >> l;
            // 性格 p との XOR が l 未満の戦士の個数。多重集合自体は変えない。
            std::cout << warriors.count_less(l, p) << '\n';
        }
    }
}
