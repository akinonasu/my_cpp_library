#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>
#include "graph/min_cost_b_flow.hpp"

using Edge = MinCostBFlowEdge;
using Wide = __int128_t;

// 最適値のほか、各辺の上下限、全頂点の需給、双対解の相補性も確認する。
void check(const std::vector<long>& b, const std::vector<Edge>& edges, bool feasible, Wide cost = 0) {
    auto [ok, ans] = min_cost_b_flow(b, edges);
    assert(ok == feasible);
    if (!ok) {
        assert(ans.flow.empty() && ans.potential.empty());
        return;
    }
    assert(ans.flow.size() == edges.size() && ans.potential.size() == b.size());
    std::vector<Wide> balance(b.size());
    Wide actual = 0;
    for (int i = 0; i < int(edges.size()); ++i) {
        auto [u, v, l, r, c] = edges[i];
        long f = ans.flow[i];
        assert(l <= f && f <= r);
        balance[u] += f;
        balance[v] -= f;
        actual += Wide(c) * f;
        Wide reduced = Wide(c) + ans.potential[u] - ans.potential[v];
        if (f < r) assert(reduced >= 0);
        if (f > l) assert(reduced <= 0);
    }
    for (int i = 0; i < int(b.size()); ++i) assert(balance[i] == b[i]);
    assert(actual == cost && ans.cost == cost);
}

// 小さいグラフで整数流を全列挙し、解の存在と最適値を独立に求める。
void brute(const std::vector<long>& b, const std::vector<Edge>& edges) {
    std::vector<long> balance(b.size());
    Wide best = 0;
    bool found = false;
    auto dfs = [&](auto& self, int i, Wide cost) -> void {
        if (i == int(edges.size())) {
            if (balance == b && (!found || cost < best)) {
                best = cost;
                found = true;
            }
            return;
        }
        auto [u, v, l, r, c] = edges[i];
        for (long f = l; f <= r; ++f) {
            balance[u] += f;
            balance[v] -= f;
            self(self, i + 1, cost + Wide(c) * f);
            balance[u] -= f;
            balance[v] += f;
        }
    };
    dfs(dfs, 0, 0);
    check(b, edges, found, best);
}

int main() {
    check({}, {}, true);
    check({0}, {}, true);
    check({-1}, {}, false);
    check({2, -2}, {{0, 1, 0, 1, -10}}, false);
    check({-2, 2}, {{0, 1, -3, -1, 7}}, true, -14);
    // 需給と無関係な成分の負閉路と自己辺も使う。
    check({1, -1, 0, 0}, {{0, 1, 0, 2, 6}, {2, 3, 0, 4, -5}, {3, 2, 0, 3, 1}, {0, 0, -2, 2, -1}}, true, -8);

    std::vector<Edge> choices;
    for (int u : {0, 1})
        for (int v : {0, 1})
            for (int l = -1; l <= 1; ++l)
                for (int r = l; r <= 1; ++r)
                    for (int c = -1; c <= 1; ++c) choices.push_back({u, v, l, r, c});
    for (auto a : choices)
        for (auto b : choices)
            for (int x = -3; x <= 3; ++x) brute({x, -x}, {a, b});

    std::mt19937 rng(20261215);
    for (int trial = 0; trial < 5000; ++trial) {
        int n = 1 + rng() % 5, m = rng() % 9;
        std::vector<Edge> edges;
        std::vector<long> b(n);
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n;
            long l = long(rng() % 5) - 2, r = l + rng() % 3;
            long f = l + rng() % (r - l + 1);
            edges.push_back({u, v, l, r, long(rng() % 21) - 10});
            b[u] += f;
            b[v] -= f;
        }
        if (trial % 2) {
            ++b[rng() % n];
            if (trial % 3) --b[rng() % n];
        }
        brute(b, edges);
    }

    // 最大級の負閉路。費用の絶対値は 10^21 で 64 bit を超える。
    constexpr long k = 1'000'000'000;
    std::vector<Edge> ring;
    for (int i = 0; i < 1000; ++i) ring.push_back({i % 100, (i + 1) % 100, -k, k, -k});
    check(std::vector<long>(100), ring, true, -Wide(1000) * k * k);
    for (auto& edge : ring) edge.upper = -k;
    check(std::vector<long>(100), ring, true, Wide(1000) * k * k);
    // 単価の拡大と換算単価の計算は long の範囲を超えうる。
    constexpr long c = std::numeric_limits<long>::max() / 2;
    check({2, -2}, {{0, 1, -1, 3, c}, {1, 0, 0, 2, -c + 1}}, true, Wide(2) * c);
}
