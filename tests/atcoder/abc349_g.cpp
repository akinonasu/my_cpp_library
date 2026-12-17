#include "data_structure/unionfind/range_parallel_unionfind.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // 後半を元の列の逆順コピーにする。左右を外側から中心へ向かって対応付けると、同方向の区間併合になる。
    RangeParallelUnionFind uf(2 * n);
    auto rev = [n](int i) { return 2 * n - 1 - i; };
    for (int i = 0; i < n; ++i) uf.merge(i, rev(i), 1);
    for (int i = 0; i < n; ++i) uf.merge(i - a[i], rev(i + a[i]), a[i]);

    // 回文をさらに 1 つ広げられない条件は、その両端の成分が異なる値を持つこと。
    std::vector<std::vector<int>> different(2 * n);
    for (int i = 0; i < n; ++i) {
        int l = i - a[i] - 1, r = i + a[i] + 1;
        if (l < 0 || r >= n) continue;
        int u = uf.leader(l), v = uf.leader(r);
        if (u == v) {
            std::cout << "No\n";
            return 0;
        }
        different[u].push_back(v);
        different[v].push_back(u);
    }

    // 値は何種類でも使えるので、成分の初出順に隣と衝突しない最小の正整数を選べる。
    std::vector<int> value(2 * n), used(n + 1, -1);
    std::cout << "Yes\n";
    for (int i = 0; i < n; ++i) {
        int u = uf.leader(i);
        if (value[u] == 0) {
            for (int v : different[u]) used[value[v]] = i;
            value[u] = 1;
            while (used[value[u]] == i) ++value[u];
        }
        std::cout << value[u] << (i + 1 == n ? '\n' : ' ');
    }
}
