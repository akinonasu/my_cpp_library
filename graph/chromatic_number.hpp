#pragma once
#include <bit>
#include <cassert>
#include <vector>

// 無向グラフの彩色数（隣接頂点を異なる色で塗る最小色数）。空グラフは 0、自己ループがあれば -1。
// 0 <= n <= 20。辺は片方向だけの記録でもよく、多重辺も可。時間 O(m + n 2^n)、追加空間 O(2^n)。
inline int chromatic_number(const std::vector<std::vector<int>>& g) {
    assert(g.size() <= 20);
    int n = int(g.size());
    std::vector<int> adj(n);
    for (int u = 0; u < n; ++u) {
        for (int v : g[u]) {
            assert(0 <= v && v < n);
            if (u == v) return -1;
            adj[u] |= 1 << v;
            adj[v] |= 1 << u;
        }
    }

    // 頂点集合 s に含まれる独立集合の数を、最下位の頂点を使うかどうかで求める。
    // 包除原理で同じ数の項をまとめる。全体の符号は 0 判定に影響しない。
    int size = 1 << n;
    std::vector<int> independent(size), freq(size + 1);
    independent[0] = freq[1] = 1;
    for (int s = 1; s < size; ++s) {
        int v = std::countr_zero(unsigned(s)), rest = s & (s - 1);
        independent[s] = independent[rest] + independent[rest & ~adj[v]];
        freq[independent[s]] += std::popcount(unsigned(s)) % 2 ? -1 : 1;
    }

    // k 個の独立集合で全頂点を覆う方法の数は、符号を除いて Σ freq[i] i^k。上限は 2^(nk)。
    // 各法は 2^30 より大きく、必要な法は高々 13 個。法の差の素因数は全て step を割るので互いに素。
    constexpr int step = 2 * 3 * 5 * 7 * 11 * 13;
    int ans = n;
    for (int t = 0; 30 * t < n * (ans - 1); ++t) {
        int mod = step * (40000 + t) + 1;
        std::vector<long> sum(ans);
        for (int i = 1; i <= independent.back(); ++i) {
            if (!freq[i]) continue;
            long x = freq[i];
            for (int k = 1; k < ans; ++k) {
                x = x * i % mod;
                sum[k] += x;
            }
        }
        for (int k = 1; k < ans; ++k) {
            if (sum[k] % mod != 0) ans = k;
        }
    }
    return ans;
}
