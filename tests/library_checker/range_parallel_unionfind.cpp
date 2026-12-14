#include "data_structure/unionfind/unionfind.hpp"
#include "math/modint.hpp"

#include <bit>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<mint> sum(n);
    for (auto& x : sum) std::cin >> x;

    // uf[h] の各頂点は長さ 2^h の区間の左端。同じ区間対の併合は一度だけ下へ伝える。
    std::vector<UnionFind> uf;
    for (int len = 1; len <= n; len *= 2) uf.emplace_back(n - len + 1);
    mint ans = 0;
    auto merge = [&](auto&& self, int h, int a, int b) -> void {
        if (h == 0) {
            int u = uf[0].leader(a), v = uf[0].leader(b);
            if (u == v) return;
            ans += sum[u] * sum[v];
            uf[0].merge(u, v);
            sum[uf[0].leader(u)] = sum[u] + sum[v];
            return;
        }
        if (!uf[h].merge(a, b)) return;
        int half = 1 << (h - 1);
        self(self, h - 1, a, b);
        self(self, h - 1, a + half, b + half);
    };
    while (q--) {
        int k, a, b;
        std::cin >> k >> a >> b;
        if (k > 0) {
            // 両端から最長の 2 冪長を取れば全体を覆える。中央が重複してもよい。
            int h = std::bit_width(unsigned(k)) - 1;
            int offset = k - (1 << h);
            merge(merge, h, a, b);
            if (offset) merge(merge, h, a + offset, b + offset);
        }
        std::cout << ans << '\n';
    }
}
