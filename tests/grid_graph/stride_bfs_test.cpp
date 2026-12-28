#include "grid_graph/stride_bfs.hpp"
#include "grid_graph/bfs.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <queue>
#include <random>
#include <vector>

// 小規模盤面では通れる直線を始点・終点の全組から求めて BFS する。
Grid<int> brute(const Grid<char>& g, const std::vector<GridPos>& starts, int k, GridStrideDirections dirs) {
    Grid<int> dist(g.h(), g.w(), -1);
    std::queue<GridPos> q;
    for (auto s : starts) {
        if (g[s] == '#' || dist[s] == 0) continue;
        dist[s] = 0;
        q.push(s);
    }
    while (!q.empty()) {
        auto p = q.front();
        q.pop();
        for (int i = 0; i < g.size(); ++i) {
            auto t = g.pos(i);
            if (dist[t] != -1) continue;
            int dr = t.first - p.first, dc = t.second - p.second;
            int len = std::max(std::abs(dr), std::abs(dc));
            if (len == 0 || len > k) continue;
            bool orthogonal = dr == 0 || dc == 0;
            bool diagonal = std::abs(dr) == std::abs(dc);
            if (!(orthogonal && dirs != GridStrideDirections::diagonal) && !(diagonal && dirs != GridStrideDirections::orthogonal)) continue;
            int step_r = (dr > 0) - (dr < 0), step_c = (dc > 0) - (dc < 0);
            bool ok = true;
            for (int j = 1; j <= len; ++j) {
                if (g(p.first + step_r * j, p.second + step_c * j) == '#') ok = false;
            }
            if (!ok) continue;
            dist[t] = dist[p] + 1;
            q.push(t);
        }
    }
    return dist;
}

int main() {
    using D = GridStrideDirections;
    constexpr std::array directions{D::orthogonal, D::diagonal, D::eight};
    constexpr int huge = std::numeric_limits<int>::max();
    {
        Grid g{"S.#", "..G"};
        assert(grid_stride_bfs(g, g.find('S'), 2)[g.find('G')] == 2);
        assert(grid_stride_bfs(g, GridPos{0, 2}, 2) == Grid<int>(2, 3, -1));
        assert(grid_stride_bfs(g, std::vector<GridPos>{}, huge) == Grid<int>(2, 3, -1));
        assert(grid_stride_bfs(Grid<char>(0, 4), std::vector<GridPos>{}, 1) == Grid<int>(0, 4, -1));
        Grid one{"."};
        for (auto dirs : directions) assert(grid_stride_bfs(one, GridPos{0, 0}, huge, '#', dirs)(0, 0) == 0);
        Grid blocked{".@."};
        assert(grid_stride_bfs(blocked, GridPos{0, 0}, huge, '@')(0, 2) == -1);
        Grid<int> numeric(2, 3, 1);
        numeric(0, 1) = 0;
        auto passable = [&](int r, int c) { return numeric(r, c) != 0; };
        assert(grid_stride_bfs(numeric, GridPos{0, 0}, 2, passable)(0, 2) == 3);
        assert(grid_stride_bfs(2, 3, std::vector<GridPos>{{0, 1}, {1, 0}, {1, 0}}, 2, passable)(1, 2) == 1);
        assert(grid_stride_bfs(2, 3, GridPos{0, 1}, 2, passable) == Grid<int>(2, 3, -1));
    }
    // 3x3 の全壁配置・全始点を検証。壁を始点に指定するケースも含む。
    for (int mask = 0; mask < (1 << 9); ++mask) {
        Grid<char> g(3, 3, '.');
        for (int i = 0; i < g.size(); ++i) if (mask >> i & 1) g[g.pos(i)] = '#';
        for (int i = 0; i < g.size(); ++i) {
            auto s = g.pos(i);
            for (int k : {1, 2, 3, huge}) {
                for (auto dirs : directions) assert(grid_stride_bfs(g, s, k, '#', dirs) == brute(g, {s}, k, dirs));
            }
            assert(grid_stride_bfs(g, s, 1) == grid_bfs(g, s));
            assert(grid_stride_bfs(g, s, 1, '#', D::eight) == grid_bfs<8>(g, s));
        }
    }
    // 2x3 の全壁配置・全始点集合。重複始点も入れる。
    for (int mask = 0; mask < (1 << 6); ++mask) {
        Grid<char> g(2, 3, '.');
        for (int i = 0; i < g.size(); ++i) if (mask >> i & 1) g[g.pos(i)] = '#';
        for (int source_mask = 0; source_mask < (1 << 6); ++source_mask) {
            std::vector<GridPos> starts;
            for (int i = 0; i < g.size(); ++i) {
                if (source_mask >> i & 1) {
                    starts.push_back(g.pos(i));
                    starts.push_back(g.pos(i));
                }
            }
            for (int k : {1, 2, 3}) {
                for (auto dirs : directions) assert(grid_stride_bfs(g, starts, k, '#', dirs) == brute(g, starts, k, dirs));
            }
        }
    }
    std::mt19937 rng(170246);
    for (int it = 0; it < 500; ++it) {
        int h = 1 + rng() % 8, w = 1 + rng() % 8;
        Grid<char> g(h, w, '.');
        for (int i = 0; i < g.size(); ++i) if (rng() % 3 == 0) g[g.pos(i)] = '#';
        std::vector<GridPos> starts(rng() % 6);
        for (auto& s : starts) s = g.pos(rng() % g.size());
        int k = 1 + rng() % 10;
        for (auto dirs : directions) assert(grid_stride_bfs(g, starts, k, '#', dirs) == brute(g, starts, k, dirs));
    }
    // 大きな K でもマス数に比例した回数しか判定しない。
    for (auto dirs : directions) {
        long calls = 0;
        auto dist = grid_stride_bfs(1000, 1000, GridPos{0, 0}, huge, [&](int, int) { ++calls; return true; }, dirs);
        assert(dist(999, 999) == (dirs == D::orthogonal ? 2 : 1));
        assert(dist(0, 1) == (dirs == D::diagonal ? -1 : 1));
        assert(calls <= 16L * dist.size() + 1);
    }
    Grid<char> long_row(1, 1000000, '.');
    assert(grid_stride_bfs(long_row, GridPos{0, 0}, 1)(0, 999999) == 999999);
    assert(grid_stride_bfs(long_row, GridPos{0, 0}, huge)(0, 999999) == 1);
    std::cout << "grid_stride_bfs: 93660 brute + 9216 K=1 + large/boundary cases\n";
}
