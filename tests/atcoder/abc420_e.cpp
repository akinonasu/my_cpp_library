#include "data_structure/unionfind/unionfind.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    UnionFind uf(n);
    std::vector<int> black(n), count(n);
    while (q--) {
        int type, u;
        std::cin >> type >> u;
        --u;
        if (type == 1) {
            int v;
            std::cin >> v;
            // 成分の根に黒頂点数を持たせる。同じ成分内への辺追加では加算されない。
            uf.merge_with(u, v - 1, [&](int root, int absorbed) { count[root] += count[absorbed]; });
        } else if (type == 2) {
            black[u] ^= 1;
            count[uf.leader(u)] += black[u] ? 1 : -1;
        } else {
            std::cout << (count[uf.leader(u)] ? "Yes" : "No") << '\n';
        }
    }
}
