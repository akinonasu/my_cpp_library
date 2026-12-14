#pragma once
#include <bit>
#include <cassert>
#include <vector>

// 無向グラフの最大独立集合を 1 つ、頂点番号の昇順で返す（半分全列挙）。
// 0 <= n <= 44。各辺は片方向の記録でもよい。多重辺可、自己ループのある頂点は選べない。
// 時間 O(m + 2^ceil(n/2))、追加空間 O(2^floor(n/2))。
inline std::vector<int> maximum_independent_set(const std::vector<std::vector<int>>& g) {
    assert(g.size() <= 44);
    int n = int(g.size());
    std::vector<unsigned long> adj(n);
    unsigned long allowed = (1UL << n) - 1;
    for (int u = 0; u < n; ++u) {
        for (int v : g[u]) {
            assert(0 <= v && v < n);
            if (u == v) allowed &= ~(1UL << u);
            adj[u] |= 1UL << v;
            adj[v] |= 1UL << u;
        }
    }

    // 前半の部分集合 s ごとに、最下位の頂点を選ぶ場合と選ばない場合を比較。
    unsigned limit = 1U << (n / 2);
    std::vector<unsigned> best(limit);
    for (unsigned s = 1; s < limit; ++s) {
        int v = std::countr_zero(s);
        unsigned rest = s & (s - 1);
        unsigned a = best[rest], b = best[rest & ~adj[v]] | (1U << v);
        best[s] = std::popcount(a) >= std::popcount(b) ? a : b;
    }

    // 後半を大きい頂点から選び、残った前半の候補に対する最適解を足す。
    unsigned long ans = 0;
    auto dfs = [&](auto&& self, unsigned long rest, unsigned long picked) -> void {
        if (rest < limit) {
            unsigned long candidate = picked | best[rest];
            if (std::popcount(candidate) > std::popcount(ans)) ans = candidate;
            return;
        }
        int v = int(std::bit_width(rest)) - 1;
        rest ^= 1UL << v;
        self(self, rest & ~adj[v], picked | (1UL << v));
        self(self, rest, picked);
    };
    dfs(dfs, allowed, 0);
    std::vector<int> res;
    for (; ans; ans &= ans - 1) res.push_back(std::countr_zero(ans));
    return res;
}
