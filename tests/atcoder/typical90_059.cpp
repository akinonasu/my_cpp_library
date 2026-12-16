#include "graph/batch_reachability.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int x, y;
        std::cin >> x >> y;
        g[x - 1].push_back(y - 1);
    }

    // グラフは変わらないので、問い合わせをまとめて処理できる。
    std::vector<std::pair<int, int>> queries(q);
    for (auto& [a, b] : queries) {
        std::cin >> a >> b;
        --a;
        --b;
    }
    for (bool ok : batch_reachability(g, queries)) std::cout << (ok ? "Yes\n" : "No\n");
}
