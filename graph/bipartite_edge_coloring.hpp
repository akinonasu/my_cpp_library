#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>
#include "bipartite_matching.hpp"

// 二部多重グラフの最小辺彩色。左右の頂点は独立に 0 始まり。辺は {左, 右} の列。
// {最大次数 D, 入力順の辺の色 [0, D)} を返す。辺がなければ {0, {}}。
// 総頂点数 n、辺数 m として 3m は int に収まること。追加空間 O(n+m)。
// 時間 O(n + m√(m/D) log(D+1))（m = 0 なら O(1)）。
inline std::pair<int, std::vector<int>> bipartite_edge_coloring(int left_size, int right_size, const std::vector<std::pair<int, int>>& edges) {
    assert(left_size >= 0 && right_size >= 0);
    if (edges.empty()) return {0, {}};
    int k = 0;
    std::vector<int> left(left_size), right(right_size);
    for (auto [u, v] : edges) {
        assert(0 <= u && u < left_size && 0 <= v && v < right_size);
        k = std::max(k, ++left[u]);
        k = std::max(k, ++right[v]);
    }

    // 同じ側の頂点を次数和が k 以下の間まとめ、各頂点の次数を圧縮後の頂点番号に置き換える。
    // 隣り合う 2 組の次数和は k を超えるので、各側 O(m/k) 頂点で済む。
    auto pack = [&](std::vector<int>& degree) {
        std::vector<int> sums(1);
        for (int& d : degree) {
            if (sums.back() + d > k) sums.push_back(0);
            sums.back() += d;
            d = int(sums.size()) - 1;
        }
        return sums;
    };
    auto a = pack(left), b = pack(right);
    int n = int(std::max(a.size(), b.size()));
    a.resize(n);
    b.resize(n);
    std::vector<std::pair<int, int>> all;
    all.reserve(n * k);
    for (auto [u, v] : edges) all.emplace_back(left[u], right[v]);

    // 両側の不足次数の和は等しい。補助辺を足して k 正則にする。
    for (int u = 0, v = 0; u < n; ++u) {
        for (; a[u] < k; ++a[u]) {
            while (b[v] == k) ++v;
            all.emplace_back(u, v);
            ++b[v];
        }
    }

    std::vector<int> color(n * k), ids(n * k), pl(n * k), pr(n * k);
    std::iota(ids.begin(), ids.end(), 0);
    auto solve = [&](auto&& self, std::vector<int>& es, int d, int first) -> void {
        if (d == 1) {
            for (int e : es) color[e] = first;
            return;
        }
        if (d % 2) {
            // 正則二部グラフには完全マッチングがある。多重辺からは 1 本だけ取る。
            std::vector<std::vector<int>> g(n);
            for (int e : es) g[all[e].first].push_back(all[e].second);
            std::vector<int> mate(n, -1);
            for (auto [u, v] : bipartite_matching(g, n)) mate[u] = v;
            std::erase_if(es, [&](int e) {
                auto [u, v] = all[e];
                if (mate[u] != v) return false;
                mate[u] = -1;
                color[e] = first + d - 1;
                return true;
            });
        }

        // 偶数本の接続辺を各頂点でペアにする。左右のペアを交互にたどると偶閉路に分かれる。
        std::vector<int> pending(2 * n, -1);
        auto pair_edge = [&](int e, int v, std::vector<int>& partner) {
            int& f = pending[v];
            if (f == -1) {
                f = e;
            } else {
                partner[e] = f;
                partner[f] = e;
                f = -1;
            }
        };
        for (int e : es) {
            auto [u, v] = all[e];
            pair_edge(e, u, pl);
            pair_edge(e, n + v, pr);
        }

        // 各ペアを 1 本ずつに分け、次数が半分の正則グラフを 2 個得る。
        std::vector<int> x, y;
        x.reserve(es.size() / 2);
        y.reserve(es.size() / 2);
        for (int e : es) {
            while (pl[e] != -1) {
                int f = pl[e];
                pl[e] = pl[f] = -1;
                x.push_back(e);
                y.push_back(f);
                e = pr[f];
            }
        }
        self(self, x, d / 2, first);
        self(self, y, d / 2, first + d / 2);
    };
    solve(solve, ids, k, 0);
    color.resize(edges.size());
    return {k, std::move(color)};
}

// 左から右への隣接リスト版。辺の順は左の頂点番号順、各行の記録順。辺がない場合も左側の頂点を走査する。
inline std::pair<int, std::vector<int>> bipartite_edge_coloring(const std::vector<std::vector<int>>& g, int right_size) {
    std::vector<std::pair<int, int>> edges;
    for (int u = 0; u < int(g.size()); ++u) {
        for (int v : g[u]) edges.emplace_back(u, v);
    }
    return bipartite_edge_coloring(int(g.size()), right_size, edges);
}
