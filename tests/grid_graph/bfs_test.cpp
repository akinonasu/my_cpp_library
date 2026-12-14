#include "grid_graph/bfs.hpp"

#include <cassert>
#include <vector>

int main() {
    const GridPos s{0, 0};
    const Grid single{"."};
    assert(grid_bfs(single, s)[s] == 0);
    assert(grid_bfs_path(single, s, s) == std::vector<GridPos>{s});

    // 4 近傍では行き止まりだが、8 近傍なら斜めに進める。
    const Grid diagonal{".#", "#."};
    const GridPos t{1, 1};
    assert(grid_bfs(diagonal, s)[t] == -1);
    assert(grid_bfs_path(diagonal, s, t).empty());
    assert(grid_bfs<8>(diagonal, s)[t] == 1);
    assert((grid_bfs_path<8>(diagonal, s, t) == std::vector<GridPos>{s, t}));

    // 壁を迂回する最短経路は一意。
    const Grid detour{"S#G", "..."};
    const auto goal = detour.find('G');
    const auto dist = grid_bfs(detour, s);
    assert(dist(0, 1) == -1 && dist[goal] == 4);
    assert(grid_path_string(grid_bfs_path(detour, s, goal)) == "DRRU");
}
