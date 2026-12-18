#include "data_structure/unionfind/enumerable_unionfind.hpp"

#include <algorithm>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    EnumerableUnionFind uf(n);
    while (q--) {
        int type, u;
        std::cin >> type >> u;
        --u;
        if (type == 1) {
            int v;
            std::cin >> v;
            uf.merge(u, v - 1);
        } else {
            auto vertices = uf.members(u);
            // 列挙順は不定なので、出力する成分だけ番号順に並べる。
            std::ranges::sort(vertices);
            for (int i = 0; i < int(vertices.size()); ++i) {
                if (i > 0) std::cout << ' ';
                std::cout << vertices[i] + 1;
            }
            std::cout << '\n';
        }
    }
}
