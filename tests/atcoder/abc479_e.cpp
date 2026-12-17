#include "graph/tree_dp.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<int>> g(n);
    std::vector<std::pair<int, int>> edges(n - 1);
    for (auto& [u, v] : edges) {
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    // 逆順で子から親へ部分木サイズを集計する。
    auto [order, parent] = tree_order(g);
    std::vector<int> size(n, 1);
    for (int i = n - 1; i > 0; --i) {
        int v = order[i];
        size[parent[v]] += size[v];
    }

    // 辺を切って親側が大きければ、全体に加算して子の部分木だけ打ち消す。
    std::vector<long> diff(n);
    for (int i = 0; i < n - 1; ++i) {
        auto [u, v] = edges[i];
        int child = parent[u] == v ? u : v;
        if (size[child] > n / 2) {
            diff[child] += i + 1;
        } else {
            diff[0] += i + 1;
            diff[child] -= i + 1;
        }
    }

    // 順方向で親から子へ差分を伝える。全体で時間・空間 O(N)。
    for (int v : order) {
        if (parent[v] != -1) diff[v] += diff[parent[v]];
    }
    for (int v = 0; v < n; ++v) std::cout << diff[v] << (v + 1 == n ? '\n' : ' ');
}
