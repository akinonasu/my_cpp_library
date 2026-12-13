#include "data_structure/unionfind/persistent_unionfind.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    PersistentUnionFind uf(n);
    // version[k + 1] は G_k の版番号。G_{-1} は初期版 0。
    std::vector<int> version(q + 1);
    for (int i = 0; i < q; ++i) {
        int t, k, u, v;
        std::cin >> t >> k >> u >> v;
        if (t == 0) {
            version[i + 1] = uf.merge(version[k + 1], u, v);
        } else {
            std::cout << uf.same(version[k + 1], u, v) << '\n';
        }
    }
}
