#include "graph/heavy_light_decomposition.hpp"
#include "utility/input.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    int n = read_val<int>();
    // 辺の入力は 0-indexed なので隣接リストをそのまま作る。
    std::vector<std::vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        auto [u, v] = read_pair<int, int>();
        g[u].push_back(v);
        g[v].push_back(u);
    }
    auto hld = HeavyLightDecomposition::from_graph(std::move(g));

    // mex >= 1 のパスは 0 を通る。全組から、根の同じ子の部分木に収まる組を引く。
    long ans = long(n) * (n + 1) / 2;
    for (int v = 1; v < n; ++v) {
        if (hld.parent(v) != 0) continue;
        long s = hld.subtree_size(v);
        ans -= s * (s + 1) / 2;
    }

    // 必要なパスは常に根を通る。端点 u 側にパスを延ばす選択肢を u 自身も含めて数える。
    auto side = [&](int u, int v) -> long {
        if (u != 0) return hld.subtree_size(u);
        return n - hld.subtree_size(hld.jump(0, v, 1));
    };
    int x = 0, y = 0;
    for (int k = 1; k < n; ++k) {
        // mex >= k+1 のために 0,...,k を結ぶ最短のパスを保つ。枝分かれしたら以後は 0 組。
        int xy = hld.dist(x, y), xk = hld.dist(x, k), yk = hld.dist(y, k);
        if (xy + xk == yk) x = k;
        else if (xy + yk == xk) y = k;
        else if (xk + yk != xy) break;
        ans += side(x, y) * side(y, x);
    }
    std::cout << ans << '\n';
}
