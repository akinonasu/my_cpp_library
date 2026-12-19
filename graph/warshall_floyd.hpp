#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// ワーシャルフロイド法。辺の重みと有限の最短距離の絶対値は INF 未満とする。
// 初期化 O(n^2)、add_edge は O(1)。辺を追加してから build() を O(n^3) で 1 回行う。
// 以降の辺追加・重み減少には update を使う。時間 O(n^2)。保持空間 O(n^2)。
// 距離・到達判定 O(1)、負閉路判定 O(n)、経路復元は経路長に比例。
// 負閉路がある場合は has_negative_cycle() のみ有効。空グラフも可。
template <class T = long>
struct DynamicFloydWarshall {
    static constexpr T INF = std::numeric_limits<T>::max() / 3;

    explicit DynamicFloydWarshall(int n) : n_(n), d_(n, std::vector<T>(n, INF)), next_(n, std::vector<int>(n, -1)) {
        assert(n >= 0);
        for (int i = 0; i < n; ++i) {
            d_[i][i] = 0;
            next_[i][i] = i;
        }
    }

    // {行き先, 重み} の隣接リスト。無向辺は両方向に記録する。構築 O(n^2+m)。別途 build が必要。
    explicit DynamicFloydWarshall(const std::vector<std::vector<std::pair<int, T>>>& g)
        : DynamicFloydWarshall(int(g.size())) {
        for (int v = 0; v < n_; ++v)
            for (auto [u, cost] : g[v]) add_edge(v, u, cost, true);
    }

    // 既定は無向辺。directed が真なら from から to への有向辺。
    void add_edge(int from, int to, T cost, bool directed = false) {
#ifdef LOCAL
        assert(!built_ && "DynamicFloydWarshall: use update() after build()");
#endif
        assert(valid_edge(from, to, cost));
        relax(from, to, cost, to);
        if (!directed) relax(to, from, cost, from);
    }

    void build() {
#ifdef LOCAL
        assert(!built_ && "DynamicFloydWarshall: build() already called");
#endif
        for (int k = 0; k < n_; ++k) {
            for (int i = 0; i < n_; ++i) {
                if (d_[i][k] == INF) continue;
                for (int j = 0; j < n_; ++j) {
                    if (d_[k][j] == INF) continue;
                    relax(i, j, d_[i][k] + d_[k][j], next_[i][k]);
                }
            }
        }
#ifdef LOCAL
        built_ = true;
#endif
    }

    // 既定は無向辺。いずれかの距離が短くなったかを返す。
    bool update(int from, int to, T cost, bool directed = false) {
#ifdef LOCAL
        assert(built_ && "DynamicFloydWarshall: call build() before update()");
#endif
        assert(valid_edge(from, to, cost));
        bool changed = update_directed(from, to, cost);
        if (!directed) changed |= update_directed(to, from, cost);
        return changed;
    }

    // 到達不能なら INF。fw[from, to] でも取得できる。
    T dist(int from, int to) const {
#ifdef LOCAL
        assert(built_ && "DynamicFloydWarshall: call build() before querying");
#endif
        assert(0 <= from && from < n_ && 0 <= to && to < n_);
        return d_[from][to];
    }

    T operator[](int from, int to) const { return dist(from, to); }

    bool is_reachable(int from, int to) const { return dist(from, to) != INF; }

    bool has_negative_cycle() const {
#ifdef LOCAL
        assert(built_ && "DynamicFloydWarshall: call build() before querying");
#endif
        for (int i = 0; i < n_; ++i) {
            if (d_[i][i] < 0) return true;
        }
        return false;
    }

    // 到達不能なら空。同じ頂点ならその頂点のみ。
    std::vector<int> get_path(int from, int to) const {
        if (!is_reachable(from, to)) return {};
        std::vector<int> path{from};
        while (from != to) {
            from = next_[from][to];
            if (from == -1 || int(path.size()) == n_) return {};
            path.push_back(from);
        }
        return path;
    }

    void dump() const {
#ifdef LOCAL
        for (const auto& row : d_) {
            std::cerr << '[';
            for (int j = 0; j < n_; ++j) {
                if (j) std::cerr << ' ';
                if (row[j] == INF) std::cerr << "INF";
                else std::cerr << row[j];
            }
            std::cerr << "]\n";
        }
#endif
    }

private:
    int n_;
#ifdef LOCAL
    bool built_ = false;
#endif
    std::vector<std::vector<T>> d_;
    std::vector<std::vector<int>> next_;

    bool valid_edge(int u, int v, T cost) const {
        return 0 <= u && u < n_ && 0 <= v && v < n_
            && cost < INF && (!std::numeric_limits<T>::is_signed || cost > -INF);
    }

    void relax(int u, int v, T cost, int first) {
        if (cost >= d_[u][v]) return;
        // 負閉路で値が減り続けても、次の緩和で最大 3 項を安全に足せるようにする。
        if constexpr (std::numeric_limits<T>::is_signed) cost = std::max(cost, T(-INF));
        d_[u][v] = cost;
        next_[u][v] = first;
    }

    bool update_directed(int u, int v, T cost) {
        if (cost >= d_[u][v]) return false;
        for (int i = 0; i < n_; ++i) {
            if (d_[i][u] == INF) continue;
            for (int j = 0; j < n_; ++j) {
                if (d_[v][j] == INF) continue;
                relax(i, j, d_[i][u] + cost + d_[v][j], i == u ? v : next_[i][u]);
            }
        }
        return true;
    }
};
