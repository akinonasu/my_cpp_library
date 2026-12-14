#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
#include "data_structure/unionfind/unionfind.hpp"
#include "graph/link_cut_tree.hpp"

using Edge = std::pair<int, int>;
Edge op(Edge a, Edge b) { return std::max(a, b); }
Edge e() { return {0, -1}; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    UnionFind uf(n);
    // 元の頂点は重み 0。辺 i を頂点 n+i として挟み、経路上の最大 (重み, 辺番号) を取る。
    LinkCutTree<Edge, op, e> tree(n + m);
    std::vector<int> u(m), v(m);
    for (int i = 0; i < m; ++i) {
        int w;
        std::cin >> u[i] >> v[i] >> w;
        int removed = -1;
        if (!uf.merge(u[i], v[i])) {
            // 閉路で最も重い辺だけを外す。自己ループも新しい辺を捨てる場合に含む。
            auto [weight, j] = tree.prod(u[i], v[i]);
            if (weight < w) {
                removed = i;
            } else {
                removed = j;
                tree.cut(u[j], n + j);
                tree.cut(v[j], n + j);
            }
        }
        if (removed != i) {
            tree.set(n + i, {w, i});
            tree.link(u[i], n + i);
            tree.link(n + i, v[i]);
        }
        std::cout << removed << (i + 1 == m ? '\n' : ' ');
    }
}
