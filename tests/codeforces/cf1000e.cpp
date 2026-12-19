#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

#include "graph/bfs.hpp"
#include "graph/lowlink.hpp"

// Codeforces 1000E: https://codeforces.com/problemset/problem/1000/E
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    // 橋で分かれない頂点を縮約すると、橋だけを辺に持つ木になる。
    auto res = lowlink(g);
    int k = *std::max_element(res.component.begin(), res.component.end()) + 1;
    std::vector<std::vector<int>> tree(k);
    for (auto [u, v] : res.bridges) {
        int a = res.component[u], b = res.component[v];
        tree[a].push_back(b);
        tree[b].push_back(a);
    }

    // s-t のどの経路にも必要な辺の数は、縮約木上の距離に等しい。
    auto farthest = [&](int start) {
        auto d = bfs(tree, start);
        auto it = std::max_element(d.begin(), d.end());
        return std::pair{int(it - d.begin()), *it};
    };
    std::cout << farthest(farthest(0).first).second << '\n';
}
