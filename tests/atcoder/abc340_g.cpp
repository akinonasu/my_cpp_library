#include "graph/parent_tree.hpp"
#include "graph/tree_dp.hpp"
#include "graph/virtual_tree.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<int>> groups(n), g(n);
    for (int v = 0; v < n; ++v) {
        int a;
        std::cin >> a;
        groups[a - 1].push_back(v);
    }
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        g[u - 1].push_back(v - 1);
        g[v - 1].push_back(u - 1);
    }

    // 葉の色を固定すると、その色の頂点と分岐点だけ残せばよい。全色で O(N log N)。
    Tree tree(tree_order(g).second);
    mint ans = 0;
    for (const auto& vertices : groups) {
        if (vertices.empty()) continue;
        auto t = virtual_tree(tree, vertices);
        int m = int(t.vertex.size());
        std::vector<mint> prod(m, 1), single(m);
        for (int i = m - 1; i >= 0; --i) {
            // 親につなぐ場合、別の色の頂点は葉にできないので子を 1 本以上選ぶ。
            mint ways = prod[i];
            if (!t.marked[i]) ways -= 1;
            // ここが最上部なら別の色では 2 本以上必要。同じ色なら単独の 1 頂点も数える。
            ans += t.marked[i] ? ways : ways - single[i];
            int p = t.parent[i];
            if (p != -1) {
                prod[p] *= 1 + ways;
                single[p] += ways;
            }
        }
    }
    std::cout << ans << '\n';
}
