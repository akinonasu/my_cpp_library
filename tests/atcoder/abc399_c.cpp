#include "data_structure/unionfind/unionfind.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    UnionFind uf(n);
    int removed = 0;
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        // 既につながっている 2 頂点を結ぶと閉路になる。
        // merge に成功した辺だけで各連結成分の全域木ができる。
        if (!uf.merge(u - 1, v - 1)) ++removed;
    }
    std::cout << removed << '\n';
}
