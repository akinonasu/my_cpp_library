#include "grid_graph/bfs.hpp"

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <limits>
#include <queue>
#include <random>
#include <vector>

// 新旧 API と独立した、盤面の全距離を求める BFS。
template <int D, class F>
Grid<int> reference(int h, int w, const std::vector<GridPos>& starts, F passable, bool filter_starts) {
    Grid<int> ans(h, w, -1);
    std::queue<GridPos> q;
    for (auto p : starts) {
        if (ans[p] == 0 || (filter_starts && !passable(p.first, p.second))) continue;
        ans[p] = 0;
        q.push(p);
    }
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                int len = std::abs(dr) + std::abs(dc);
                if (len == 0 || (D == 4 && len != 1)) continue;
                int nr = r + dr, nc = c + dc;
                if (nr < 0 || h <= nr || nc < 0 || w <= nc) continue;
                if (ans(nr, nc) != -1 || !passable(nr, nc)) continue;
                ans(nr, nc) = ans(r, c) + 1;
                q.emplace(nr, nc);
            }
        }
    }
    return ans;
}

Grid<int> truncate(Grid<int> dist, int max_dist) {
    for (int r = 0; r < dist.h(); ++r)
        for (int& d : dist[r])
            if (d > max_dist) d = -1;
    return dist;
}

template <int D>
void check(const Grid<char>& g, const std::vector<GridPos>& starts, int max_dist) {
    auto passable = [&](int r, int c) { return g(r, c) != '#'; };
    auto full = reference<D>(g.h(), g.w(), starts, passable, true);
    assert(full == grid_bfs<D>(g, starts));
    assert(grid_bfs_within<D>(g, starts, max_dist) == truncate(full, max_dist));

    // predicate 版は文字の壁判定版と異なり、通過不能な始点でも距離 0。
    full = reference<D>(g.h(), g.w(), starts, passable, false);
    assert(full == grid_bfs<D>(g, starts, passable));
    auto expected = truncate(full, max_dist);
    assert(grid_bfs_within<D>(g, starts, max_dist, passable) == expected);
    assert(grid_bfs_within<D>(g.h(), g.w(), starts, max_dist, passable) == expected);
}

int main() {
    Grid diagonal{".#", "#."};
    GridPos s{0, 0}, t{1, 1};
    assert(grid_bfs_within(diagonal, s, 1)[t] == -1);
    assert(grid_bfs_within<8>(diagonal, s, 1)[t] == 1);
    assert(grid_bfs_within<8>(diagonal, s, 0)[t] == -1);

    Grid line{"..X...."};
    std::vector<GridPos> starts{{0, 2}, {0, 0}, {0, 6}, {0, 6}};
    auto dist = grid_bfs_within(line, starts, 1, 'X');
    assert(dist(0, 0) == 0 && dist(0, 1) == 1 && dist(0, 2) == -1);
    assert(dist(0, 3) == -1 && dist(0, 4) == -1 && dist(0, 5) == 1 && dist(0, 6) == 0);
    assert(grid_bfs_within(line, GridPos{0, 2}, 5, 'X') == Grid<int>(1, 7, -1));
    auto passable = [&](int r, int c) { return line(r, c) != 'X'; };
    dist = grid_bfs_within(line, GridPos{0, 2}, 1, passable);
    assert(dist(0, 2) == 0 && dist(0, 1) == 1 && dist(0, 3) == 1 && dist(0, 0) == -1);
    assert(dist == grid_bfs_within(1, 7, GridPos{0, 2}, 1, passable));

    // 実際に距離上限より遠い候補を展開しないことを関数呼び出しの回数でも確かめる。
    Grid<int> board(10, 10, 0);
    int calls = 0;
    auto visit = [&](int, int) { ++calls; return true; };
    assert(grid_bfs_within(board, GridPos{5, 5}, 0, visit)(5, 5) == 0 && calls == 0);
    auto one = grid_bfs_within(board, GridPos{5, 5}, 1, visit);
    assert(one(5, 6) == 1 && one(5, 7) == -1 && calls == 4);

    // 3×3 全盤面、すべての距離上限、4/8 近傍をそれぞれ比較。
    for (int mask = 0; mask < 512; ++mask) {
        Grid<char> g(3, 3, '.');
        for (int i = 0; i < g.size(); ++i)
            if ((mask >> i) & 1) g[g.pos(i)] = '#';
        std::vector<GridPos> ps{{0, 0}, {2, 2}, {0, 0}};
        for (int limit = 0; limit <= 9; ++limit) {
            check<4>(g, ps, limit);
            check<8>(g, ps, limit);
        }
    }

    std::mt19937 rng(348383);
    for (int i = 0; i < 1000; ++i) {
        int h = int(rng() % 13), w = int(rng() % 13);
        Grid<char> g(h, w, '.');
        for (int j = 0; j < g.size(); ++j)
            if (rng() % 3 == 0) g[g.pos(j)] = '#';
        std::vector<GridPos> ps;
        int k = h > 0 && w > 0 ? int(rng() % 20) : 0;
        for (int j = 0; j < k; ++j) ps.emplace_back(int(rng() % h), int(rng() % w));
        int limit = i % 10 == 0 ? std::numeric_limits<int>::max() : int(rng() % (h * w + 1));
        check<4>(g, ps, limit);
        check<8>(g, ps, limit);
    }

    // 最大盤面。空の始点、距離 0、盤面全域を含む上限、4/8 近傍の境界を数式と照合する。
    constexpr int n = 1000;
    Grid<char> open(n, n, '.');
    auto empty = grid_bfs_within(open, std::vector<GridPos>{}, 123);
    auto zero = grid_bfs_within(open, GridPos{500, 500}, 0);
    auto small = grid_bfs_within(open, GridPos{500, 500}, 499);
    auto wide = grid_bfs_within<8>(open, GridPos{500, 500}, 499);
    auto all = grid_bfs_within(open, GridPos{500, 500}, std::numeric_limits<int>::max());
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            int d = std::abs(r - 500) + std::abs(c - 500);
            int e = std::max(std::abs(r - 500), std::abs(c - 500));
            assert(empty(r, c) == -1);
            assert(zero(r, c) == (d == 0 ? 0 : -1));
            assert(small(r, c) == (d <= 499 ? d : -1));
            assert(wide(r, c) == (e <= 499 ? e : -1));
            assert(all(r, c) == d);
        }
    }
}
