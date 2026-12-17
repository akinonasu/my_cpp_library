#include "data_structure/monoid.hpp"
#include "graph/tree_dp.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    while (q--) {
        int n;
        std::cin >> n;
        std::vector<std::vector<int>> g(n);
        for (int i = 1; i < n; ++i) {
            int a, b;
            std::cin >> a >> b;
            --a;
            --b;
            g[a].push_back(b);
            g[b].push_back(a);
        }

        // 胴体の各頂点に脚を 2 本残す。次数 3 の頂点は端にしかできない。
        auto put_edge = [&](int len, int, int v) { return g[v].size() == 3 ? 1 : len; };
        auto put_vertex = [&](int len, int v) { return g[v].size() >= 3 ? len + 1 : 0; };

        // 各頂点を端とする最長の胴体を全方位木 DP で求める。時間・空間 O(N)。
        // 長さ 1 の場合だけは次数 2 で足り、N >= 3 の木なら必ず作れる。
        using M = monoid::Max<int>;
        auto best = rerooting(g, M::e, M::op, put_edge, put_vertex);
        std::cout << std::max(1, *std::max_element(best.begin(), best.end())) << '\n';
    }
}
