#include <iostream>
#include <utility>
#include <vector>

#include "data_structure/unionfind/unionfind.hpp"

// Codeforces 2060E: https://codeforces.com/problemset/problem/2060/E
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n, m_f, m_g;
        std::cin >> n >> m_f >> m_g;
        std::vector<std::pair<int, int>> edges_f;
        edges_f.reserve(m_f);
        for (int i = 0; i < m_f; ++i) {
            int u, v;
            std::cin >> u >> v;
            edges_f.emplace_back(u - 1, v - 1);
        }
        UnionFind target(n);
        for (int i = 0; i < m_g; ++i) {
            int u, v;
            std::cin >> u >> v;
            target.merge(u - 1, v - 1);
        }

        // 目標の成分をまたぐ辺は必ず消し、同じ成分内の辺は残す。
        UnionFind kept(n);
        int erased = 0;
        for (auto [u, v] : edges_f) {
            if (target.same(u, v)) kept.merge(u, v);
            else ++erased;
        }
        // 残った成分数を目標と一致させるまで、成分を結ぶ辺を足す。
        std::cout << erased + kept.count() - target.count() << '\n';
    }
}
