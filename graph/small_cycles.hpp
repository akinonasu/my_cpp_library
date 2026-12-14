#pragma once
#include <algorithm>
#include <array>
#include <utility>
#include <vector>

// 単純無向グラフの各三角形について f(a, b, c) を 1 回呼ぶ。各辺は両向きに格納する。
// a, b, c は (次数, 頂点番号) の昇順。f を除き時間 O(n + m√m)、追加空間 O(n + m)。
template <class F>
void enumerate_triangles(const std::vector<std::vector<int>>& g, F f) {
    int n = int(g.size());
    std::vector<std::vector<int>> out(n);
    for (int a = 0; a < n; ++a) {
        for (int b : g[a]) {
            if (std::pair{g[a].size(), a} < std::pair{g[b].size(), b}) out[a].push_back(b);
        }
    }

    // 各頂点の出次数は O(√m)。a の行き先に印を付け、a → b → c と a → c を照合する。
    std::vector<int> mark(n, -1);
    for (int a = 0; a < n; ++a) {
        for (int c : out[a]) mark[c] = a;
        for (int b : out[a]) {
            for (int c : out[b]) {
                if (mark[c] == a) f(a, b, c);
            }
        }
    }
}

// 無向グラフの各辺を含む、相異なる 4 頂点からなる閉路の個数を入力順に返す。
// 多重辺は別々に数え、自己ループは無視する。各答えは long に収まること。
// 辺数 m として時間 O(n + m√m)、追加空間 O(n + m)。
inline std::vector<long> count_four_cycles_per_edge(int n, const std::vector<std::pair<int, int>>& edges) {
    int m = int(edges.size());
    std::vector<std::array<int, 3>> sorted;
    sorted.reserve(m);
    for (int i = 0; i < m; ++i) {
        auto [u, v] = edges[i];
        if (u != v) sorted.push_back({std::min(u, v), std::max(u, v), i});
    }
    std::sort(sorted.begin(), sorted.end());

    // 同じ端点の辺をまとめ、代表辺の番号と本数を持つ。
    struct Arc {
        int to, id, count;
    };
    std::vector<std::vector<Arc>> g(n);
    std::vector<int> rep(m, -1);
    for (int l = 0, r; l < int(sorted.size()); l = r) {
        auto [u, v, id] = sorted[l];
        r = l;
        while (r < int(sorted.size()) && sorted[r][0] == u && sorted[r][1] == v) {
            rep[sorted[r][2]] = id;
            ++r;
        }
        g[u].push_back({v, id, r - l});
        g[v].push_back({u, id, r - l});
    }

    auto lower = [&](int u, int v) { return std::pair{g[u].size(), u} < std::pair{g[v].size(), v}; };
    for (auto& row : g) {
        std::sort(row.begin(), row.end(), [&](Arc a, Arc b) { return lower(a.to, b.to); });
    }
    std::vector<long> ans(m), paths(n);
    std::vector<int> touched;
    for (int x = 0; x < n; ++x) {
        // 閉路で最大の頂点 x を固定し、x → y → z の 2 辺路を終点ごとに数える。
        auto visit = [&](auto f) {
            for (Arc a : g[x]) {
                if (!lower(a.to, x)) break;
                for (Arc b : g[a.to]) {
                    if (!lower(b.to, x)) break;
                    f(a, b);
                }
            }
        };
        visit([&](Arc a, Arc b) {
            if (paths[b.to] == 0) touched.push_back(b.to);
            paths[b.to] += long(a.count) * b.count;
        });
        visit([&](Arc a, Arc b) {
            // 中継点の異なる経路だけと組み合わせ、今の経路の 2 辺にだけ加算する。
            long other = paths[b.to] - long(a.count) * b.count;
            ans[a.id] += b.count * other;
            ans[b.id] += a.count * other;
        });
        for (int z : touched) paths[z] = 0;
        touched.clear();
    }
    for (int i = 0; i < m; ++i) {
        if (rep[i] != -1) ans[i] = ans[rep[i]];
    }
    return ans;
}
