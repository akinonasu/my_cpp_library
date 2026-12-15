#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstddef>
#include <unordered_map>
#include <vector>

// 無向グラフの彩色多項式。x 色で隣接頂点を異なる色に塗る方法の数を、定数項から n 次までの係数で返す。
// 0 <= n <= 20。片方向の記録・多重辺も可。自己ループがあれば零多項式。T では 1,...,n で除算できること。
// 誘導部分グラフの独立集合多項式が D 種類なら期待時間 O(m + n 2^n + D n^3)、追加空間 O(2^n + D n)。
template <class T>
std::vector<T> chromatic_polynomial(const std::vector<std::vector<int>>& g) {
    assert(g.size() <= 20);
    int n = int(g.size());
    if (!n) return {T(1)};
    std::vector<int> adj(n);
    for (int u = 0; u < n; ++u) {
        for (int v : g[u]) {
            assert(0 <= v && v < n);
            if (u == v) return std::vector<T>(n + 1);
            adj[u] |= 1 << v;
            adj[v] |= 1 << u;
        }
    }

    // 各頂点集合 s の独立集合を大きさ別に数える。同じ多項式は 1 個だけ保存し、全係数で一致を判定する。
    using Poly = std::array<int, 21>;
    auto hash = [](const Poly& p) {
        std::size_t h = 0;
        for (int x : p) h = h * 1000003 + x;
        return h;
    };
    std::unordered_map<Poly, int, decltype(hash)> freq;
    std::vector<const Poly*> f(1 << n);
    Poly empty{1};
    f[0] = &empty;
    for (int s = 1; s < (1 << n); ++s) {
        int v = std::countr_zero(unsigned(s)), rest = s & (s - 1);
        Poly p = *f[rest];
        // 頂点 v を使う場合だけその隣接頂点を除く。
        const Poly& q = *f[rest & ~adj[v]];
        for (int d = 1; d <= n; ++d) p[d] += q[d - 1];
        auto it = freq.try_emplace(p, 0).first;
        ++it->second;
        f[s] = &it->first; // 再ハッシュでも要素へのポインタは有効。
    }

    // 非空の独立集合を k 個順に選ぶ。包除で全頂点を覆い、サイズの和が n なら重複もない。
    // 同じ多項式では 1 次係数（集合の大きさ）も同じなので、包除の符号ごとまとめられる。
    std::vector<T> ordered(n + 1);
    for (const auto& [p, count] : freq) {
        int weight = (n - p[1]) % 2 ? -count : count;
        int deg = n;
        while (p[deg] == 0) --deg;
        std::array<T, 21> power{};
        power[0] = 1;
        for (int k = 1; k <= n; ++k) {
            // (p - 1)^k の最小次数は k。降順に更新して k 未満の項は参照しない。
            for (int d = std::min(n, k * deg); d >= k; --d) {
                T sum = 0;
                for (int i = 1; i <= std::min(deg, d - k + 1); ++i) sum += power[d - i] * p[i];
                power[d] = sum;
            }
            ordered[k] += power[n] * weight;
        }
    }

    // 実際に使う k 色を選ぶので、求める多項式は Σ ordered[k] * binom(x, k)。
    std::vector<T> ans(n + 1), binom(n + 1);
    binom[0] = 1;
    for (int k = 1; k <= n; ++k) {
        T inv = T(1) / k;
        for (int i = k; i >= 1; --i) {
            binom[i] = (binom[i - 1] - binom[i] * (k - 1)) * inv;
            ans[i] += ordered[k] * binom[i];
        }
        binom[0] = 0;
    }
    return ans;
}
