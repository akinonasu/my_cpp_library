#include "geometry/distance/manhattan_mst.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdint>
#include <random>
#include <utility>
#include <vector>

using Wide = __int128_t;

Wide distance(Point a, Point b) {
    Wide dx = Wide(a.x) - b.x, dy = Wide(a.y) - b.y;
    return (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy);
}

// 完全グラフ上の Prim 法。
Wide prim(const std::vector<Point>& points) {
    int n = int(points.size());
    if (!n) return 0;
    std::vector<Wide> d(n, Wide(1) << 100);
    std::vector<bool> seen(n);
    d[0] = 0;
    Wide total = 0;
    for (int k = 0; k < n; ++k) {
        int u = -1;
        for (int v = 0; v < n; ++v)
            if (!seen[v] && (u == -1 || d[v] < d[u])) u = v;
        seen[u] = true;
        total += d[u];
        for (int v = 0; v < n; ++v) d[v] = std::min(d[v], distance(points[u], points[v]));
    }
    return total;
}

void check(const std::vector<Point>& points) {
    int n = int(points.size());
    auto tree = manhattan_mst(points);
    assert(int(tree.edges.size()) == std::max(0, n - 1));
    assert(tree.cost == prim(points));
    std::vector<std::vector<int>> g(n);
    Wide total = 0;
    for (auto [i, j] : tree.edges) {
        assert(0 <= i && i < j && j < n);
        g[i].push_back(j);
        g[j].push_back(i);
        total += distance(points[i], points[j]);
    }
    assert(tree.cost == total);
    if (!n) return;
    std::vector<int> queue{0};
    std::vector<bool> seen(n);
    seen[0] = true;
    for (int i = 0; i < int(queue.size()); ++i) {
        for (int v : g[queue[i]]) {
            if (seen[v]) continue;
            seen[v] = true;
            queue.push_back(v);
        }
    }
    assert(int(queue.size()) == n);
}

int main() {
    check({{LONG_MIN, LONG_MIN}, {LONG_MAX, LONG_MAX}});
    check({{LONG_MIN, LONG_MAX}, {LONG_MAX, LONG_MIN}, {0, 0}, {LONG_MAX, LONG_MAX}});
    check(std::vector<Point>(100, {LONG_MIN, 0}));
    for (int mask = 0; mask < (1 << 12); ++mask) {
        std::vector<Point> points;
        for (int i = 0; i < 12; ++i)
            if (mask >> i & 1) points.emplace_back(i % 4, i / 4);
        check(points);
    }
    std::mt19937_64 rng(41871);
    const long coord[] = {LONG_MIN, LONG_MIN + 1, -1, 0, 1, LONG_MAX - 1, LONG_MAX};
    for (int rep = 0; rep < 5000; ++rep) {
        auto draw = [&]() { return rep % 2 ? long(rng() % 13) - 6 : coord[rng() % 7]; };
        std::vector<Point> points(rng() % 25);
        for (auto& p : points) p = {draw(), draw()};
        check(points);
    }
}
