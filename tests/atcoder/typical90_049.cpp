#include "graph/minimum_spanning_tree.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<std::pair<int, long>>> g(n + 1);
    while (m--) {
        long cost;
        int l, r;
        std::cin >> cost >> l >> r;
        // 両端に 0 を置いた隣接 XOR 差分では、区間反転でこの2点だけが変わる。
        g[l - 1].emplace_back(r, cost);
        g[r].emplace_back(l - 1, cost);
    }
    // 各成分内の差分の XOR は不変。連結なら道上の辺を使って任意の2点を反転できる。
    auto [ok, cost] = minimum_spanning_tree(g);
    std::cout << (ok ? cost : -1) << '\n';
}
