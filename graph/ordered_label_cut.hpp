#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>
#include "max_flow.hpp"

// n 個の変数に [0, k) のラベルを割り当て、単項費用と Monge な二項費用の和を最小化する。
// n >= 0, k >= 1。費用は負でもよい。各表の幅 R = 最大値 - 最小値 として、
// 単項の R の総和 + 二項の R の総和の 2 倍 < LONG_MAX なら十分。調整後の最小カットが LONG_MAX 以上なら overflow_error。
// 構築 O(nk+1)、add_unary O(k)、add_pair 償却 O(k^2)、fix O(1)。二項が m 個なら
// V = n(k-1)+2 頂点、E = O(nk + mk^2) 辺。solve は O(nk + V^2 E + V)、空間 O(nk + E + 1)。V, 2E は int に収まること。
struct OrderedLabelCut {
    explicit OrderedLabelCut(int n, int k) : n_(n), k_(k) {
        assert(n >= 0 && k >= 1 && long(n) * (k - 1) + 2 <= std::numeric_limits<int>::max());
        unary_.resize(n);
        for (auto& row : unary_) row.resize(k);
        fixed_.assign(n, -1);
    }

    // x[v] = a の費用に cost[a] を加える。
    void add_unary(int v, const std::vector<long>& cost) {
        assert(0 <= v && v < n_ && int(cost.size()) == k_);
        for (int a = 0; a < k_; ++a) unary_[v][a] += cost[a];
    }

    // cost[x[u]][x[v]] を加える。k × k 表で、隣接 2 × 2 の左上 + 右下 <= 右上 + 左下 が必要。
    void add_pair(int u, int v, const std::vector<std::vector<long>>& cost) {
        assert(0 <= u && u < n_ && 0 <= v && v < n_ && int(cost.size()) == k_);
        for (int i = 0; i < k_; ++i) assert(int(cost[i].size()) == k_);

        // C[a][b] = C[a][k-1] + C[0][b] - C[0][k-1] + Σ_{1<=i<=a, b<j<k} d[i][j]。
        // 和の項は「x[u] >= i かつ x[v] < j」で切れる有向辺にする。
        for (int a = 0; a < k_; ++a) {
            unary_[u][a] += cost[a].back();
            unary_[v][a] += __int128_t(cost[0][a]) - cost[0].back();
        }
        for (int i = 1; i < k_; ++i) {
            for (int j = 1; j < k_; ++j) {
                __int128_t d = __int128_t(cost[i][j - 1]) + cost[i - 1][j] - cost[i - 1][j - 1] - cost[i][j];
                assert(d >= 0);
                if (d > 0) edges_.push_back({id(u, i), id(v, j), capacity(d)});
            }
        }
    }

    // x[v] を label に固定する。同じ変数に矛盾する指定は不可。
    void fix(int v, int label) {
        assert(0 <= v && v < n_ && 0 <= label && label < k_);
        assert(fixed_[v] == -1 || fixed_[v] == label);
        fixed_[v] = label;
    }

    // {最小費用, 各座標が最小の最適解} を返す。追加や再計算も可能。
    std::pair<__int128_t, std::vector<int>> solve() const {
        int s = n_ * (k_ - 1), t = s + 1;
        MaxFlow flow(t + 1);
        for (auto [u, v, cap] : edges_) flow.add_edge(u, v, cap);

        __int128_t offset = 0;
        for (int v = 0; v < n_; ++v) {
            const auto& row = unary_[v];
            int f = fixed_[v];
            __int128_t base = f == -1 ? *std::min_element(row.begin(), row.end()) : row[f];
            offset += base;
            // s から t への鎖。逆向きの辺で s 側を先頭からの連続部分に限り、唯一の切れ目 a に課金する。
            for (int a = 0; a < k_; ++a) {
                int l = a == 0 ? s : id(v, a);
                int r = a + 1 == k_ ? t : id(v, a + 1);
                long cap = f != -1 && f != a ? inf : capacity(row[a] - base);
                if (cap > 0) flow.add_edge(l, r, cap);
                if (l != s && r != t) flow.add_edge(r, l, inf);
            }
        }

        // カットが inf 未満なら、禁止辺も inf で打ち切った辺も使わない。
        long cut = flow.flow(s, t);
        if (cut == inf) throw std::overflow_error("OrderedLabelCut: cut too large");
        auto side = flow.min_cut(s);
        std::vector<int> x(n_);
        for (int v = 0; v < n_; ++v) {
            for (int a = 1; a < k_; ++a) x[v] += side[id(v, a)];
        }
        return {offset + cut, std::move(x)};
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "n=" << n_ << " k=" << k_ << " edges=" << edges_.size() << " fixed:";
        for (int f : fixed_) std::cerr << ' ' << f;
        std::cerr << '\n';
#endif
    }

private:
    struct Edge {
        int from, to;
        long cap;
    };
    static constexpr long inf = std::numeric_limits<long>::max();
    int n_, k_;
    std::vector<std::vector<__int128_t>> unary_;
    std::vector<int> fixed_;
    std::vector<Edge> edges_;

    int id(int v, int a) const { return v * (k_ - 1) + a - 1; }
    static long capacity(__int128_t w) { return w < inf ? long(w) : inf; }
};
