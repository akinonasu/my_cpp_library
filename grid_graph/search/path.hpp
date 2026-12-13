#pragma once
#include <algorithm>
#include <cassert>
#include <string>
#include <vector>
#include "../core/grid_base.hpp"

namespace internal {

// 経路が必要なときだけ親の頂点番号を記録する。始点・未到達の親は -1。
inline std::vector<GridPos> grid_trace(const Grid<int>& parent, GridPos start, GridPos goal) {
    assert(parent.in(goal));
    if (start != goal && parent[goal] == -1) return {};
    std::vector<GridPos> path{goal};
    while (path.back() != start) path.push_back(parent.pos(parent[path.back()]));
    std::reverse(path.begin(), path.end());
    return path;
}

}  // namespace internal

// 4 近傍の経路を移動列に変換。連続する 2 マスは上下左右に隣接すること。空・1 点なら空文字列。
// 経路長を L として時間・空間 O(L)。
inline std::string grid_path_string(const std::vector<GridPos>& path) {
    std::string res;
    for (int i = 1; i < int(path.size()); ++i) {
        auto [r, c] = path[i - 1];
        auto [nr, nc] = path[i];
        int d = 0;
        while (d < 4 && (nr - r != dr4[d] || nc - c != dc4[d])) ++d;
        assert(d < 4);
        res += dir_chars[d];
    }
    return res;
}
