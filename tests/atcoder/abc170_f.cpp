#include "grid_graph/stride_bfs.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int h, w, k, sr, sc, tr, tc;
    std::cin >> h >> w >> k >> sr >> sc >> tr >> tc;
    std::vector<std::string> rows(h);
    for (auto& row : rows) std::cin >> row;
    Grid g(rows);
    auto dist = grid_stride_bfs(g, GridPos{sr - 1, sc - 1}, k, '@');
    std::cout << dist(tr - 1, tc - 1) << '\n';
}
