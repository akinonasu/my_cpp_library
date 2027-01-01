// ABC491向け独自練習問題（公式問題の解答ではありません）。
// Source: https://github.com/akinonasu/my_cpp_library/blob/main/math/predictions/abc491/one_day_shortcut/main.cpp
#include "graph/parent_tree.hpp"
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        std::cin >> a >> b;
        --a;
        --b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    Tree tree(g);
    std::vector<long> diff(n);
    for (int v = 0; v < n; ++v) diff[0] += tree.depth(v);
    for (int v = 1; v < n; ++v) diff[v] = n - 2L * tree.subtree_size(v);
    auto total = tree.root_path_sums(diff);
    while (q--) {
        int s, u, v;
        std::cin >> s >> u >> v;
        --s;
        --u;
        --v;
        int du = tree.dist(s, u), dv = tree.dist(s, v);
        if (du > dv) {
            std::swap(u, v);
            std::swap(du, dv);
        }
        int h = du + 1, d = dv;
        if (h >= d) {
            std::cout << total[s] << '\n';
            continue;
        }
        int k = (d + h) / 2 + 1;
        int t = tree.jump(s, v, k - 1), z = tree.jump(s, v, k);
        long m = tree.parent(z) == t ? tree.subtree_size(z) : n - tree.subtree_size(t);
        long benefit = m * (k - h) + (n - m) * (d - k) + total[z] - total[v];
        std::cout << total[s] - benefit << '\n';
    }
}
