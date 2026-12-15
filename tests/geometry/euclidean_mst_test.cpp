#include <algorithm>
#include <cassert>
#include <cmath>
#include <numeric>
#include <random>
#include <tuple>
#include <vector>
#include "geometry/euclidean_mst.hpp"

// 完全グラフで Kruskal 法を実行し、距離の二乗の列を比較する。同率なら任意の木でよい。
void check(const std::vector<Point>& p) {
    int n = int(p.size());
    auto dist = [&](int i, int j) {
        long x = p[i].x - p[j].x, y = p[i].y - p[j].y;
        return x * x + y * y;
    };
    std::vector<std::tuple<long, int, int>> edges;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < i; ++j) edges.emplace_back(dist(i, j), i, j);
    std::sort(edges.begin(), edges.end());
    std::vector<int> group(n);
    auto join = [&](int i, int j) {
        int a = group[i], b = group[j];
        if (a == b) return false;
        std::replace(group.begin(), group.end(), a, b);
        return true;
    };
    std::vector<long> expected, actual;
    std::iota(group.begin(), group.end(), 0);
    for (auto [d, i, j] : edges)
        if (join(i, j)) expected.push_back(d);

    auto [cost, tree] = euclidean_mst(p);
    long double total = 0;
    std::iota(group.begin(), group.end(), 0);
    for (auto [i, j] : tree) {
        assert(0 <= i && i < j && j < n);
        assert(join(i, j));
        actual.push_back(dist(i, j));
        total += std::sqrt(static_cast<long double>(dist(i, j)));
    }
    std::sort(actual.begin(), actual.end());
    assert(actual == expected && cost == total);
}

int main() {
    check(std::vector<Point>(50, {2, -3}));
    check({{7, 1}, {7, 7}, {7, -3}, {7, 1}, {7, -3}, {7, 2}});
    check({{5, 0}, {3, 4}, {4, 3}, {-4, 3}, {-3, 4}, {-5, 0}, {0, 5}, {0, -5}, {3, -4}, {4, -3}, {-4, -3}, {-3, -4}});
    constexpr long h = 1'000'000'000;
    check({{-h, h}, {h, h}, {h, -h}, {-h, -h}, {h, -h + 1}, {-h, h - 1}});
    check({{-h, -h}, {h, h}});
    for (int mask = 0; mask < 1 << 12; ++mask) {
        std::vector<Point> p;
        for (int i = 0; i < 12; ++i)
            if (mask >> i & 1) p.emplace_back(i % 4, i / 4);
        check(p);
    }
    std::mt19937 rng(9253);
    for (int iter = 0; iter < 2000; ++iter) {
        std::vector<Point> p(rng() % 28);
        int bound = iter % 2 ? h : 4;
        auto draw = [&]() { return long(rng() % (2 * bound + 1)) - bound; };
        for (auto& point : p) point = {draw(), draw()};
        check(p);
    }
}
