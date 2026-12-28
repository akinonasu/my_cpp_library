#include "grid_graph/stride_bfs.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, sr, sc, tr, tc;
    std::cin >> n >> sr >> sc >> tr >> tc;
    std::vector<std::string> rows(n);
    for (auto& row : rows) std::cin >> row;
    Grid g(rows);
    // 盤内での直進の長さは n 未満なので、n を上限にすれば十分。
    auto dist = grid_stride_bfs(g, GridPos{sr - 1, sc - 1}, n, '#', GridStrideDirections::diagonal);
    std::cout << dist(tr - 1, tc - 1) << '\n';
}
