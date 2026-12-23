#include "data_structure/unionfind/unionfind.hpp"
#include "geometry/enumerate_close_pairs.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w, k;
    std::cin >> h >> w >> k;
    std::vector<Point> walls(k);
    for (auto& p : walls) {
        long r, c;
        std::cin >> r >> c;
        p = {2 * r, 2 * c};
    }
    std::sort(walls.begin(), walls.end());  // 点対列挙時の近い座標へのアクセスをまとめる。

    UnionFind uf(k + 2);
    int a = k, b = k + 1;
    for (int i = 0; i < k; ++i) {
        auto [r, c] = walls[i];
        // 左上と右下が行き来できないのは、壁が外周の上・右と下・左をつなぐとき。
        if (r == 2 || c == 2L * w) uf.merge(i, a);
        if (r == 2L * h || c == 2) uf.merge(i, b);
    }
    // 空きマスの4近傍を遮る壁は8近傍連結。座標を倍にすると距離3以下が8近傍。
    for (auto [i, j] : enumerate_close_pairs(walls, 3)) uf.merge(i, j);
    std::cout << (uf.same(a, b) ? "No" : "Yes") << '\n';
}
