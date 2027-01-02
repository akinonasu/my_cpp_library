#include "graph/tree_dp.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        long w;
        std::cin >> u >> v >> w;
        --u;
        --v;
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }
    std::vector<long> d(n);
    for (long& x : d) std::cin >> x;
    // 自分自身は候補にせず、隣の頂点へ進むときに初めてその地点の観光費を加える。
    auto ans = rerooting(g, [] { return 0L; },
                         [](long a, long b) { return std::max(a, b); },
                         [&](long x, int, int to, long w) { return std::max(x, d[to]) + w; },
                         [](long x, int) { return x; });
    for (long x : ans) std::cout << x << '\n';
}
