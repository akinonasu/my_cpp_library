#include "data_structure/binary_trie.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    BinaryTrie<30> values;
    values.insert(0);  // 初期状態の 0 を残したまま操作する。
    while (q--) {
        char op;
        long x;
        std::cin >> op >> x;
        if (op == '+') {
            values.insert(x);
        } else if (op == '-') {
            values.erase(x);  // 重複があっても 1 個だけ削除する。
        } else {
            std::cout << values.max_xor(x) << '\n';
        }
    }
}
