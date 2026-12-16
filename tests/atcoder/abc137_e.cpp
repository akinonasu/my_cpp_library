#include "graph/bellman_ford.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    long p;
    std::cin >> n >> m >> p;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        long c;
        std::cin >> a >> b >> c;
        // 1 分当たりの利益 c - p を最大化する代わりに、符号を反転して最短路を求める。
        g[a - 1].emplace_back(b - 1, p - c);
    }

    // 負閉路を通ってゴールに到達できるときだけ、利益に上限がない。
    auto result = bellman_ford(g, 0);
    std::cout << (result.negative[n - 1] ? -1 : std::max(0L, -result.dist[n - 1])) << '\n';
}
