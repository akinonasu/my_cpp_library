#include "graph/chromatic_polynomial.hpp"
#include "math/modint.hpp"

#include <cassert>
#include <vector>

using Graph = std::vector<std::vector<int>>;

// 各辺は番号の大きな方から小さな方へ記録し、頂点ごとに全ての色を試す。
int brute(const Graph& g, int colors) {
    std::vector<int> color(g.size());
    auto dfs = [&](auto&& self, int u) -> int {
        if (u == int(g.size())) return 1;
        int ans = 0;
        for (int c = 0; c < colors; ++c) {
            bool ok = true;
            for (int v : g[u]) {
                if (color[v] == c) ok = false;
            }
            if (ok) {
                color[u] = c;
                ans += self(self, u + 1);
            }
        }
        return ans;
    };
    return dfs(dfs, 0);
}

mint evaluate(const std::vector<mint>& p, mint x) {
    mint value = 0;
    for (int i = int(p.size()) - 1; i >= 0; --i) value = value * x + p[i];
    return value;
}

int main() {
    assert((chromatic_polynomial<mint>({}) == std::vector<mint>{1}));
    assert((chromatic_polynomial<mint>({{1, 1}, {0}, {}}) == std::vector<mint>{0, 0, -1, 1}));
    assert(chromatic_polynomial<mint>({{1}, {1}}) == std::vector<mint>(3));
    assert((chromatic_polynomial<StaticModInt<5>>({{1}, {2}, {0}}) == std::vector<StaticModInt<5>>{0, 2, 2, 1}));

    // 5 頂点以下の全単純グラフ。n + 1 点での一致を調べれば全係数が決まる。
    for (int n = 0; n <= 5; ++n) {
        for (int mask = 0; mask < (1 << (n * (n - 1) / 2)); ++mask) {
            Graph g(n);
            int i = 0;
            for (int u = 0; u < n; ++u) {
                for (int v = 0; v < u; ++v) {
                    if (mask >> i++ & 1) g[u].push_back(v);
                }
            }
            auto p = chromatic_polynomial<mint>(g);
            assert(int(p.size()) == n + 1);
            for (int k = 0; k <= n; ++k) assert(evaluate(p, k) == brute(g, k));
        }
    }

    // 最大頂点数の閉路。高次係数と大きな色数での剰余も検証する。
    Graph cycle(20);
    for (int u = 0; u < 20; ++u) cycle[u].push_back((u + 1) % 20);
    auto p = chromatic_polynomial<mint>(cycle);
    assert(p[20] == 1 && p[19] == -20);
    for (int k = -10; k <= 10; ++k) assert(evaluate(p, k) == mint(k - 1).pow(20) + (k - 1));
}
