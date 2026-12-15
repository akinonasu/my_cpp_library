#include "graph/bfs.hpp"
#include "grid_graph/bfs.hpp"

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

    int n;
    std::cin >> n;
    std::vector<GridPos> pos(n + 1);
    std::vector<int> energy(n);
    int start = -1;
    for (int i = 0; i < n; ++i) {
        int r, c;
        std::cin >> r >> c >> energy[i];
        pos[i] = {r - 1, c - 1};
        if (grid[pos[i]] == 'S') start = i;
    }
    if (start == -1) {
        std::cout << "No\n";
        return 0;
    }
    pos[n] = grid.find('T');

    // 薬 i を使い、途中で他の薬を使わずに届く薬とゴールへ有向辺を張る。
    std::vector<std::vector<int>> g(n + 1);
    for (int i = 0; i < n; ++i) {
        auto dist = grid_bfs(grid, pos[i]);
        for (int j = 0; j <= n; ++j) {
            int d = dist[pos[j]];
            if (i != j && 0 <= d && d <= energy[i]) g[i].push_back(j);
        }
    }
    // 到達可能なら単純路があるので、同じ薬を 2 回使う必要はない。
    std::cout << (bfs(g, start)[n] != -1 ? "Yes" : "No") << '\n';
}
