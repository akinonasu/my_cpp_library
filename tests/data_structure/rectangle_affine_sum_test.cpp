#include "data_structure/rectangle_affine_sum.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <utility>
#include <vector>

int main() {
    RectangleAffineSum<> empty({});
    empty.apply(-1, -1, 1, 1, 2, 7);
    assert(empty.size() == 0 && empty.sum(-1, -1, 1, 1) == 0);

    // 同座標の未追加点は、先に行った変換の定数項を受け取らない。
    RectangleAffineSum<> dup({{0, 0}, {0, 0}, {0, 0}}, {2});
    dup.apply(0, 0, 1, 1, 2, 1);
    dup.apply(0, 0, 1, 1, 3, 4);
    assert(dup.sum(0, 0, 1, 1) == 19 && dup.get(2) == 0);
    dup.set(2, 8);
    dup.set(0, -3);
    dup.apply(0, 0, 1, 1, 0, 5);
    assert(dup.sum(0, 0, 1, 1) == 10 && dup.get(1) == 0);
    dup.dump();

    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    RectangleAffineSum<> edge({{lo, lo}, {0, hi - 1}, {hi, 0}}, {7, 11, 13});
    edge.apply(lo, lo, hi, hi, 1, 2);
    assert(edge.sum(lo, lo, hi, hi) == 22 && edge.get(2) == 13);

    std::mt19937 rng(8);
    auto random = [&](int n) { return int(rng() % n); };
    auto coord = [&] { return random(9) - 4; };
    for (int n = 1; n <= 80; ++n) {
        std::vector<std::pair<int, int>> points(n);
        for (auto& [x, y] : points) {
            x = coord();
            y = coord();
        }
        RectangleAffineSum<long, int> tree(points);
        std::vector<long> w(n);
        std::vector<bool> active(n);
        for (int step = 0; step < 1000; ++step) {
            int l = coord(), d = coord(), r = coord() + 1, u = coord() + 1;
            if (l > r) std::swap(l, r);
            if (d > u) std::swap(d, u);
            int i = random(n), op = random(4);
            if (op == 0) {
                active[i] = true;
                w[i] = coord();
                tree.set(i, w[i]);
            }
            long a = random(3) - 1, b = coord();
            if (op == 1) tree.apply(l, d, r, u, a, b);
            long sum = 0;
            for (int j = 0; j < n; ++j) {
                auto [x, y] = points[j];
                if (!active[j] || x < l || r <= x || y < d || u <= y) continue;
                if (op == 1) w[j] = a * w[j] + b;
                sum += w[j];
            }
            assert(tree.sum(l, d, r, u) == sum);
            assert(tree.get(i) == w[i]);
        }
    }
}
