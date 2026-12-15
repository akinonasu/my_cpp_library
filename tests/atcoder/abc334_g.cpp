#include "graph/block_cut_forest.hpp"
#include "grid_graph/connected_components.hpp"
#include "grid_graph/to_graph.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w;
    std::cin >> h >> w;
    std::vector<std::string> rows(h);
    for (auto& row : rows) std::cin >> row;
    Grid grid(rows);

    // '.' を壁にする。隣接リストには壁も孤立点として残るので、緑のマスだけを調べる。
    int components = grid_components(grid, '.').count();
    auto graph = grid_to_graph(grid, '.');
    auto cut = block_cut_forest(graph);
    auto green = grid.find_all('#');

    long total = 0;
    for (auto p : green) {
        int v = grid.id(p);
        // v の成分は、v が属すブロックの数だけに分かれる。孤立点なら成分ごと消える。
        int parts = graph[v].empty() ? 0 : int(cut.forest[v].size());
        total += components - 1 + parts;
    }
    std::cout << mint(total) / int(green.size()) << '\n';
}
