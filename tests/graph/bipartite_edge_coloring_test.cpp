#include "graph/bipartite_edge_coloring.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Edges = std::vector<std::pair<int, int>>;

void check(int l, int r, const Edges& edges) {
    auto [k, color] = bipartite_edge_coloring(l, r, edges);
    assert(color.size() == edges.size());
    // 最大次数は必要な色数の下界。各頂点の接続辺の色が重複しなければ最適性も分かる。
    std::vector<std::vector<int>> colors(l + r);
    for (int i = 0; i < int(edges.size()); ++i) {
        auto [u, v] = edges[i];
        assert(0 <= color[i] && color[i] < k);
        colors[u].push_back(color[i]);
        colors[l + v].push_back(color[i]);
    }
    int degree = 0;
    for (auto& row : colors) {
        degree = std::max(degree, int(row.size()));
        std::sort(row.begin(), row.end());
        assert(std::adjacent_find(row.begin(), row.end()) == row.end());
    }
    assert(k == degree);
}

int main() {
    check(0, 0, {});
    check(0, 3, {});
    check(3, 0, {});
    std::vector<std::vector<int>> g{{2, 1, 2}, {}, {0, 1}};
    auto [k, c] = bipartite_edge_coloring(g, 3);
    assert(k == 3 && c.size() == 5);
    assert(c[0] != c[1] && c[1] != c[2] && c[2] != c[0]);
    assert(c[3] != c[4] && c[1] != c[4]);

    // 3 × 3 の全端点対をそれぞれ 0, 1, 2 本にした全グラフ。
    for (int mask = 0; mask < 19683; ++mask) {
        Edges edges;
        int t = mask;
        for (int i = 0; i < 9; ++i, t /= 3) {
            for (int j = 0; j < t % 3; ++j) edges.emplace_back(i / 3, i % 3);
        }
        check(3, 3, edges);
    }

    std::mt19937 rng(42);
    for (int trial = 0; trial < 1000; ++trial) {
        int l = 1 + int(rng() % 60), r = 1 + int(rng() % 60);
        Edges edges(rng() % 300);
        for (auto& [u, v] : edges) {
            u = int(rng() % l);
            v = int(rng() % r);
        }
        check(l, r, edges);
    }

    // 孤立点と巨大な星を混在させる。圧縮なしで正則化すると補助辺が多すぎる。
    Edges edges;
    for (int i = 0; i < 100000; ++i) edges.emplace_back(i < 65535 ? 0 : i, i);
    check(100000, 100000, edges);
    check(1, 1, Edges(100000, {0, 0}));
}
