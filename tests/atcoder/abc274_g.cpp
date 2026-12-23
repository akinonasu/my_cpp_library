#include "graph/bipartite_independent_set.hpp"
#include "grid_graph/grid_base.hpp"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

// 壁で区切られた横一続きの空きマスに、同じ区間番号を振る。
std::pair<Grid<int>, int> label_rows(const Grid<char>& g) {
    Grid<int> id(g.h(), g.w(), -1);
    int count = 0;
    for (int r = 0; r < g.h(); ++r) {
        for (int c = 0; c < g.w(); ++c) {
            if (g(r, c) == '#') continue;
            if (c == 0 || g(r, c - 1) == '#') ++count;
            id(r, c) = count - 1;
        }
    }
    return {std::move(id), count};
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w;
    std::cin >> h >> w;
    std::vector<std::string> rows(h);
    for (auto& row : rows) std::cin >> row;
    Grid g(rows);

    // 区間の端から内側に向ければ、カメラ1台でその区間全体を監視できる。
    auto [horizontal, n] = label_rows(g);
    auto [vertical, m] = label_rows(g.transpose());
    std::vector<std::vector<int>> edges(n);
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c)
            if (g(r, c) == '.') edges[horizontal(r, c)].push_back(vertical(c, r));

    // 空きマスを辺とみなすと、全マスの監視は全辺を覆う区間（頂点）の選択になる。
    auto [row_cover, col_cover] = bipartite_vertex_cover(edges, m);
    std::cout << row_cover.size() + col_cover.size() << '\n';
}
