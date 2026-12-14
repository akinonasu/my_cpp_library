#include "data_structure/binary_trie.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    BinaryTrie<30> trie;
    while (q--) {
        int type, x;
        std::cin >> type >> x;
        if (type == 0) {
            // BinaryTrie は多重集合なので、重複する挿入を除く。
            if (trie.count(x) == 0) trie.insert(x);
        } else if (type == 1) {
            trie.erase(x);
        } else {
            std::cout << trie.min_xor(x) << '\n';
        }
    }
}
