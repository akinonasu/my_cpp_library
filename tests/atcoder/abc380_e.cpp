#include "data_structure/unionfind/unionfind.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    UnionFind uf(n);
    std::vector<int> left(n), color(n), count(n, 1);
    std::iota(left.begin(), left.end(), 0);
    std::iota(color.begin(), color.end(), 0);

    while (q--) {
        int type;
        std::cin >> type;
        if (type == 2) {
            int c;
            std::cin >> c;
            std::cout << count[c - 1] << '\n';
            continue;
        }

        int x, c;
        std::cin >> x >> c;
        --x;
        --c;
        // 同色の連続区間は分裂しない。塗り替え前の [l, r) の長さだけ個数を移す。
        int root = uf.leader(x);
        int l = left[root], r = l + uf.size(root);
        count[color[root]] -= r - l;
        count[c] += r - l;

        if (l > 0 && color[uf.leader(l - 1)] == c) {
            l = left[uf.leader(l - 1)];
            uf.merge(x, l);
        }
        if (r < n && color[uf.leader(r)] == c) uf.merge(x, r);
        // 併合で代表が変わっても、新しい代表に左端と色を記録する。
        root = uf.leader(x);
        left[root] = l;
        color[root] = c;
    }
}
