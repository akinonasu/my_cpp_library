#include "geometry/convex_layers.hpp"

#include <cassert>
#include <random>
#include <vector>

// 小さい点集合で、全点が片側にある直線を総当たりして各層の境界を求める。
std::vector<int> naive(const std::vector<Point>& p) {
    int n = int(p.size());
    std::vector<int> layer(n);
    for (int k = 1;; ++k) {
        std::vector<int> next;
        for (int i = 0; i < n; ++i) {
            if (layer[i]) continue;
            bool alone = true, boundary = false;
            for (int j = 0; j < n; ++j) {
                if (layer[j] || p[i] == p[j]) continue;
                alone = false;
                bool left = false, right = false;
                for (int t = 0; t < n; ++t) {
                    if (layer[t]) continue;
                    auto area = cross_wide(p[i], p[j], p[t]);
                    left |= area > 0;
                    right |= area < 0;
                }
                if (!left || !right) {
                    boundary = true;
                    break;
                }
            }
            if (alone || boundary) next.push_back(i);
        }
        if (next.empty()) return layer;
        for (int i : next) layer[i] = k;
    }
}

void check(const std::vector<Point>& p) {
    assert(convex_layers(p) == naive(p));
}

int main() {
    check({});
    check({{1, 1}, {1, 1}, {1, 1}});
    check({{0, 4}, {0, 1}, {0, 2}, {0, 0}, {0, 3}});
    constexpr long m = 1'000'000'000;
    check({{-m, -m}, {m, m}, {m, -m}, {-m, m}, {1, m}, {m, 0}, {0, 0}, {0, 0}, {1, 1}, {-1, 1}, {0, -1}});
    for (int mask = 0; mask < (1 << 12); ++mask) {
        std::vector<Point> p;
        for (int i = 0; i < 12; ++i)
            if (mask >> i & 1) p.emplace_back(i % 4, i / 4);
        check(p);
    }
    std::mt19937 rng(1234567);
    for (int t = 0; t < 1500; ++t) {
        std::vector<Point> p(rng() % 25);
        long bound = t % 2 == 0 ? 3 : m;
        auto coord = [&] { return long(rng() % (2 * bound + 1)) - bound; };
        for (auto& a : p) a = {coord(), coord()};
        check(p);
    }

    // 一度に 4 点しか消えない同心正方形。
    std::vector<Point> p;
    for (int r = 1; r <= 1000; ++r) {
        for (int x : {-r, r})
            for (int y : {-r, r}) p.emplace_back(x, y);
    }
    auto layer = convex_layers(p);
    for (int i = 0; i < 4000; ++i) assert(layer[i] == 1000 - i / 4);
}
