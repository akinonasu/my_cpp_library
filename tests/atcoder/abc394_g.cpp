#include "algorithm/parallel_binary_search.hpp"
#include "data_structure/unionfind/unionfind.hpp"
#include "grid_graph/grid_base.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

struct Edge {
    int u, v, height;
};

struct Query {
    int u, v, y, z;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w;
    std::cin >> h >> w;
    Grid<int> floors(h, w);
    for (int r = 0; r < h; ++r)
        for (int& x : floors[r]) std::cin >> x;

    // 隣り合うビルを渡れる最高階が高い順に、通路を追加する。
    std::vector<Edge> edges;
    for (int u = 0; u < floors.size(); ++u) {
        auto p = floors.pos(u);
        for (auto to : floors.adj(p)) {
            int v = floors.id(to);
            if (u < v) edges.push_back({u, v, std::min(floors[p], floors[to])});
        }
    }
    std::sort(edges.begin(), edges.end(), [](Edge a, Edge b) { return a.height > b.height; });

    int q;
    std::cin >> q;
    std::vector<Query> queries(q);
    for (auto& [u, v, y, z] : queries) {
        int a, b, c, d;
        std::cin >> a >> b >> y >> c >> d >> z;
        u = floors.id(a - 1, b - 1);
        v = floors.id(c - 1, d - 1);
    }

    // 各質問の両端が初めてつながる時刻（追加済みの辺数）をまとめて求める。
    UnionFind uf;
    auto reset = [&] { uf = UnionFind(floors.size()); };
    auto apply = [&](int i) { uf.merge(edges[i].u, edges[i].v); };
    auto check = [&](int i) { return uf.same(queries[i].u, queries[i].v); };
    auto time = parallel_binary_search(int(edges.size()), q, reset, apply, check);

    for (int i = 0; i < q; ++i) {
        // 出発階・到着階の低い方と、全区間を渡れる最高階の小さい方で水平移動する。
        // 同じビルなら時刻 0 で、通路による制限はない。
        int y = queries[i].y, z = queries[i].z;
        int level = std::min(y, z);
        if (time[i] > 0) level = std::min(level, edges[time[i] - 1].height);
        std::cout << y + z - 2 * level << '\n';
    }
}
