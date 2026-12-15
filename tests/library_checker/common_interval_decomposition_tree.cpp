#include "graph/common_interval_decomposition_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> p(n);
    for (int& x : p) std::cin >> x;

    auto tree = common_interval_decomposition_tree(p);
    std::cout << tree.size() << '\n';
    // 問題の出力だけ閉区間に直す。
    for (auto [parent, l, r, linear] : tree) {
        std::cout << parent << ' ' << l << ' ' << r - 1 << ' ' << (linear ? "linear" : "prime") << '\n';
    }
}
