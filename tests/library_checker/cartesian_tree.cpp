#include "graph/cartesian_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    auto tree = cartesian_tree(a);
    // 出力では根の親を -1 ではなく根自身とする。
    tree.parent[tree.root] = tree.root;
    for (int i = 0; i < n; ++i) std::cout << tree.parent[i] << (i + 1 == n ? '\n' : ' ');
}
