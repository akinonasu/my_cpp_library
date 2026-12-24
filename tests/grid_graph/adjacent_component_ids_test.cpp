#include "grid_graph/connected_components.hpp"

#include <cassert>
#include <cstdlib>
#include <random>
#include <set>
#include <type_traits>

template <int D>
void check(const GridComponents& cc) {
    for (int r = 0; r < cc.id.h(); ++r) {
        for (int c = 0; c < cc.id.w(); ++c) {
            std::set<int> expected;
            // adj を使わず周囲を直接走査する。
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    int len = std::abs(dr) + std::abs(dc);
                    if (len == 0 || (D == 4 && len != 1)) continue;
                    if (!cc.id.in(r + dr, c + dc)) continue;
                    int k = cc.id(r + dr, c + dc);
                    if (k != -1) expected.insert(k);
                }
            }
            auto actual = cc.adjacent_ids<D>({r, c});
            assert(actual.size() == int(expected.size()));
            assert(actual.empty() == expected.empty());
            assert(std::set<int>(actual.begin(), actual.end()) == expected);
        }
    }
}

int main() {
    assert(grid_components(Grid<char>{}).count() == 0);
    assert(grid_components(Grid{"#"}).adjacent_ids({0, 0}).empty());
    assert(grid_components(Grid{"."}).adjacent_ids<8>({0, 0}).empty());

    Grid ring{"###", "#.#", "###"};
    auto cc = grid_components(ring, '.');
    assert(cc.adjacent_ids({1, 1}).size() == 1);  // 四方が同じ成分
    assert(cc.adjacent_ids({0, 0}).size() == 1);  // 自分と同じ成分も対象
    auto ids = grid_components(Grid{".."}).adjacent_ids({0, 0});
    static_assert(std::is_trivially_copyable_v<decltype(ids)>);
    assert(ids.size() == 1 && *ids.begin() == 0);  // 構築元が消えても有効

    Grid cross{"#.#", ".#.", "#.#"};
    auto four = grid_components(cross, '.');
    auto eight = grid_components<8>(cross, '.');
    assert(four.adjacent_ids({1, 1}).empty());
    assert(four.adjacent_ids<8>({1, 1}).size() == 4);
    assert(eight.adjacent_ids({1, 1}).empty());
    assert(eight.adjacent_ids<8>({1, 1}).size() == 1);

    for (int mask = 0; mask < 512; ++mask) {
        Grid<int> g(3, 3);
        for (int i = 0; i < 9; ++i) g[g.pos(i)] = (mask >> i) & 1;
        auto passable = [&](int r, int c) { return g(r, c) != 0; };
        auto f = grid_components(g, passable), e = grid_components<8>(g, passable);
        check<4>(f);
        check<8>(f);
        check<4>(e);
        check<8>(e);
    }
    std::mt19937 rng(351334);
    for (int t = 0; t < 1000; ++t) {
        int h = int(rng() % 15), w = int(rng() % 15);
        Grid<char> g(h, w, '.');
        for (int i = 0; i < g.size(); ++i)
            if (rng() % 2) g[g.pos(i)] = '#';
        auto f = grid_components(g), e = grid_components<8>(g);
        check<4>(f);
        check<8>(f);
        check<4>(e);
        check<8>(e);
    }

    // 100 万マス、多数の成分。隣接 ID の列挙に成分数比例の追加領域は不要。
    constexpr int n = 1000;
    Grid<char> g(n, n, '.');
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c)
            if ((r + c) % 2) g(r, c) = '#';
    auto f = grid_components(g), e = grid_components<8>(g);
    assert(f.count() == n * n / 2 && e.count() == 1);
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            int degree = (r > 0) + (r + 1 < n) + (c > 0) + (c + 1 < n);
            int diag = ((r > 0) + (r + 1 < n)) * ((c > 0) + (c + 1 < n));
            bool wall = (r + c) % 2;
            assert(f.adjacent_ids({r, c}).size() == (wall ? degree : 0));
            assert(f.adjacent_ids<8>({r, c}).size() == (wall ? degree : diag));
            assert(e.adjacent_ids({r, c}).size() == (wall ? 1 : 0));
            assert(e.adjacent_ids<8>({r, c}).size() == 1);
        }
    }
}
