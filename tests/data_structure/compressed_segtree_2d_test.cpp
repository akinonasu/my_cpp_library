#include "data_structure/segtree/compressed_segtree_2d.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <map>
#include <numeric>
#include <random>
#include <sstream>
#include <utility>
#include <vector>

using Sum = CompressedSegTree2D<long, [](long a, long b) { return a + b; }, [] { return 0L; }>;
using Max = CompressedSegTree2D<long, [](long a, long b) { return std::max(a, b); }, [] { return LONG_MIN; }>;
using Gcd = CompressedSegTree2D<int, [](int a, int b) { return std::gcd(a, b); }, [] { return 0; }>;

int main() {
    Max empty({});
    assert(empty.size() == 0 && empty.all_prod() == LONG_MIN);
    assert(empty.get(0, 0) == LONG_MIN && empty.prod(-1, -1, 1, 1) == LONG_MIN);
    Sum single({{5, 2}, {5, 2}});
    single.set(5, 2, -3);
    assert(single.size() == 1 && single.all_prod() == -3 && single.get(5, 3) == 0);
    assert(single.prod(5, 2, 6, 3) == -3 && single.prod(4, 2, 5, 3) == 0);

    // y の等しい 2 点の一方だけを小さくしても、他方の値が残る。
    Max t({{4, 1}, {-3, 1}, {-3, -2}, {4, 1}});
    t.set(-3, 1, -6);
    t.set(-3, -2, -10);
    t.set(4, 1, 5);
    assert(t.all_prod() == 5);
    t.set(4, 1, -7);
    assert(t.all_prod() == -6 && t.prod(-4, 0, 5, 2) == -6);
    assert(t.prod(-3, -3, 4, 1) == -10 && t.prod(-3, 1, 5, 1) == LONG_MIN);
    assert(t.prod(0, -2, 4, 8) == LONG_MIN && t.get(4, 1) == -7);
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    t.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "-3: [-2:-10 1:-6]\n4: [1:-7]\n");
#else
    assert(out.str().empty());
#endif

    Sum edges({{LONG_MIN, LONG_MAX}, {LONG_MAX, LONG_MIN}, {LONG_MAX, LONG_MAX}});
    edges.set(LONG_MIN, LONG_MAX, 7);
    edges.set(LONG_MAX, LONG_MIN, 11);
    edges.set(LONG_MAX, LONG_MAX, -5);
    constexpr __int128_t end = __int128_t(LONG_MAX) + 1;
    assert(edges.prod(LONG_MIN, LONG_MIN, end, end) == 13);
    assert(edges.prod(LONG_MAX, LONG_MIN, end, LONG_MAX) == 11);
    assert(edges.prod(LONG_MIN, LONG_MAX, LONG_MAX, end) == 7);

    std::mt19937 gen(266);
    auto draw = [&](int n) { return int(gen() % n); };
    for (int n = 1; n <= 80; ++n) {
        std::vector<std::pair<long, long>> points;
        std::map<std::pair<long, long>, int> ref;
        for (int i = 0; i < n; ++i) {
            points.emplace_back(draw(13) - 6, draw(11) - 5);
            ref[points.back()] = 0;
        }
        Sum sum(points);
        Gcd gcd(points);
        assert(sum.size() == int(ref.size()));
        long total = 0;
        for (int step = 0; step < 500; ++step) {
            auto [x, y] = points[draw(n)];
            int v = draw(100);
            int& prev = ref[{x, y}];
            total += v - prev;
            prev = v;
            sum.set(x, y, v);
            gcd.set(x, y, v);
            assert(sum.get(x, y) == v && sum.all_prod() == total);
            int x1 = draw(19) - 9, x2 = draw(19) - 9, y1 = draw(19) - 9, y2 = draw(19) - 9;
            if (x1 > x2) std::swap(x1, x2);
            if (y1 > y2) std::swap(y1, y2);
            long s = 0;
            int g = 0;
            for (auto [p, value] : ref) {
                if (x1 <= p.first && p.first < x2 && y1 <= p.second && p.second < y2) {
                    s += value;
                    g = std::gcd(g, value);
                }
            }
            assert(sum.prod(x1, y1, x2, y2) == s);
            assert(gcd.prod(x1, y1, x2, y2) == g);
        }
    }
}
