#include "grid_graph/sparse_grid_components.hpp"
#include "grid_graph/connected_components.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

// 小さい盤面では各マスから探索する版と、成分の順序・面積・外周判定を照合する。
template <int D>
void check(int h, int w, const std::vector<GridPos>& walls) {
    Grid<char> g(h, w, '.');
    for (auto p : walls) g[p] = '#';
    auto dense = grid_components<D>(g);
    std::vector<bool> boundary(dense.count());
    for (int i = 0; i < g.size(); ++i) {
        auto [r, c] = g.pos(i);
        int id = dense.id(r, c);
        if (id != -1 && (r == 0 || r == h - 1 || c == 0 || c == w - 1)) boundary[id] = true;
    }
    auto parts = sparse_grid_components<D>(h, w, walls);
    assert(int(parts.size()) == dense.count());
    for (int i = 0; i < dense.count(); ++i) {
        assert(parts[i].area == dense.sizes[i]);
        assert(parts[i].touches_boundary == boundary[i]);
    }
}

int main() {
    assert(sparse_grid_components(0, 0, {}).empty());
    assert(sparse_grid_components(0, 3, {}).empty());
    assert(sparse_grid_components(2, 0, {}).empty());
    assert(sparse_grid_components(1, 1, {{0, 0}, {0, 0}}).empty());

    for (int mask = 0; mask < (1 << 16); ++mask) {
        std::vector<GridPos> walls;
        for (int i = 0; i < 16; ++i) {
            if (mask >> i & 1) walls.emplace_back(i / 4, i % 4);
        }
        check<4>(4, 4, walls);
        check<8>(4, 4, walls);
    }

    std::mt19937 rng(361);
    for (int i = 0; i < 2000; ++i) {
        int h = 1 + rng() % 15, w = 1 + rng() % 15;
        std::vector<GridPos> walls(rng() % (2 * h * w));
        for (auto& [r, c] : walls) {
            r = rng() % h;
            c = rng() % w;
        }
        check<4>(h, w, walls);
        check<8>(h, w, walls);
    }

    // 端まで long の座標を使い、面積は long を超える。中央の 1 マスは斜めにしか抜けられない。
    constexpr long m = std::numeric_limits<long>::max();
    auto parts = sparse_grid_components(m, m, {{m - 1, m - 2}, {m - 2, m - 1}, {m - 3, m - 2}, {m - 2, m - 3}});
    assert(parts.size() == 3);
    assert(parts[0].area == __int128_t(m) * m - 6 && parts[0].touches_boundary);
    assert(parts[1].area == 1 && !parts[1].touches_boundary);
    assert(parts[2].area == 1 && parts[2].touches_boundary);
}
