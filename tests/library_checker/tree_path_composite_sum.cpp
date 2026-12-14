#include "graph/tree_dp.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<mint> a(n), b(n - 1), c(n - 1);
    for (auto& x : a) std::cin >> x;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        std::cin >> u >> v >> b[i] >> c[i];
        g[u].emplace_back(v, i);
        g[v].emplace_back(u, i);
    }

    // 辺番号を重みとして渡す。辺を越えるとき、定数項は頂点数だけ加わる。
    struct State {
        mint sum;
        int count;
    };
    auto e = [] { return State{}; };
    auto merge = [](State x, State y) { return State{x.sum + y.sum, x.count + y.count}; };
    auto put_edge = [&](State x, int, int, long i) { return State{b[i] * x.sum + c[i] * x.count, x.count}; };
    auto put_vertex = [&](State x, int v) { return State{x.sum + a[v], x.count + 1}; };
    auto ans = rerooting(g, e, merge, put_edge, put_vertex);
    for (int v = 0; v < n; ++v) std::cout << ans[v].sum << (v + 1 == n ? '\n' : ' ');
}
