#include "graph/connected_components.hpp"
#include "math/choose2.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        g[a - 1].push_back(b - 1);
        g[b - 1].push_back(a - 1);
    }

    // 友達の友達をつなぎ続けると各連結成分が完全グラフになる。既存の M 辺は除く。
    long ans = -m;
    for (const auto& group : connected_components(g)) {
        long size = group.size();
        ans += choose2(size);
    }
    std::cout << ans << '\n';
}
