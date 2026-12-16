#include "data_structure/unionfind/merge_history_tree.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    MergeHistoryTree tree(n);
    for (int i = 1; i < n; ++i) {
        int p, q;
        std::cin >> p >> q;
        tree.merge(p - 1, q - 1);
    }

    // 親は必ず子より後にできる。各チームの勝つ確率を根側から選手まで累積する。
    std::vector<mint> wins(tree.node_count());
    for (int v = tree.node_count() - 1; v >= n; --v) {
        mint inv = mint(tree.size(v)).inv();
        for (int child : tree.children(v)) wins[child] = wins[v] + tree.size(child) * inv;
    }
    for (int i = 0; i < n; ++i) std::cout << wins[i] << (i + 1 == n ? '\n' : ' ');
}
