#pragma once
#include <cstdint>
#include <map>
#include <utility>
#include <vector>
#include "geometry.hpp"

// ユークリッド距離が k 以下の点対を、元の添字 (i, j), i < j の辞書順で返す。
// 座標は long 全域。同じ座標でも添字で区別し、k < 0 なら空。点数 n は int に収まること。
// 出力を m 組として時間 O(n log(n+1) + m)、空間 O(n + m)。
inline std::vector<std::pair<int, int>> enumerate_close_pairs(const std::vector<Point>& points, long k) {
    int n = int(points.size());
    if (k < 0 || n < 2) return {};

    // 同じマスでは各軸の差が k/2 以下なので、全点対が答え。マス番号の差は各軸 2 まで調べる。
    // 各マスの点数を c とすると、候補数は O(Σ c²) = O(n + m)（隣の点数を d として 2cd <= c² + d²）。
    using Wide = __int128_t;
    long width = k / 2 + 1;
    auto cell = [&](long x) -> Wide { return x / width - (x % width < 0); };
    std::map<std::pair<Wide, Wide>, std::vector<int>> grid;
    std::vector<std::vector<int>> next(n);
    for (int j = 0; j < n; ++j) {
        Wide x = cell(points[j].x), y = cell(points[j].y);
        for (Wide u = x - 2; u <= x + 2; ++u) {
            auto it = grid.lower_bound({u, y - 2});
            for (; it != grid.end() && it->first.first == u && it->first.second <= y + 2; ++it) {
                for (int i : it->second) {
                    // 二乗の前に各軸を絞ると、差の二乗和も符号付き 128 bit に収まる。
                    Wide dx = Wide(points[i].x) - points[j].x, dy = Wide(points[i].y) - points[j].y;
                    if (dx < -k || dx > k || dy < -k || dy > k) continue;
                    if (dx * dx + dy * dy <= Wide(k) * k) next[i].push_back(j);
                }
            }
        }
        grid[{x, y}].push_back(j);
    }

    // j の昇順に追加したので、i の順に連結するだけで辞書順になる。
    std::vector<std::pair<int, int>> ans;
    for (int i = 0; i < n; ++i) {
        for (int j : next[i]) ans.emplace_back(i, j);
    }
    return ans;
}
