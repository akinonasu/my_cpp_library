#include "graph/parent_tree.hpp"
#include "utility/util.hpp"
#include "math/modint.hpp"
#include "math/prime.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::vector<std::vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    Tree tree(g);
    int m = *std::max_element(a.begin(), a.end());
    auto phi = PrimeSieve(m).totient_table();
    std::vector<std::vector<int>> divisors(m + 1), vertices(m + 1);
    for (int d = 1; d <= m; ++d) {
        for (int x = d; x <= m; x += d) divisors[x].push_back(d);
    }
    // gcd は約数 d の φ(d) の和。d の倍数の頂点だけ残した森を考える。
    for (int i = 0; i < n; ++i) {
        int v = tree.vertex_at(i);
        for (int d : divisors[a[v]]) vertices[d].push_back(v);
    }
    std::vector<int> sz(n), component_size(n);
    mint ans = 0;
    for (int d = 1; d <= m; ++d) {
        const auto& vs = vertices[d];
        for (int v : vs) sz[v] = 1;
        for (int i = int(vs.size()) - 1; i >= 0; --i) {
            int v = vs[i], p = tree.parent(v);
            if (p != -1 && a[p] % d == 0) sz[p] += sz[v];
        }
        // 成分サイズ k、辺を切った片側サイズ s：経路の頂点数の和は choose2(k) + Σ s*(k-s)。
        long paths = 0;
        for (int v : vs) {
            int p = tree.parent(v);
            if (p == -1 || a[p] % d != 0) {
                component_size[v] = sz[v];
                paths += choose2(sz[v]);
            } else {
                component_size[v] = component_size[p];
                paths += long(sz[v]) * (component_size[v] - sz[v]);
            }
        }
        ans += mint(paths) * phi[d];
    }
    std::cout << ans << '\n';
}
