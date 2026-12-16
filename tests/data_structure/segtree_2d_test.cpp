#include "data_structure/segtree/segtree_2d.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <sstream>
#include <utility>
#include <vector>

using Sum = SegTree2D<int, [](int a, int b) { return a + b; }, [] { return 0; }>;
using Gcd = SegTree2D<int, [](int a, int b) { return std::gcd(a, b); }, [] { return 0; }>;

using MaxMin = std::pair<int, int>;
MaxMin op(MaxMin a, MaxMin b) { return {std::max(a.first, b.first), std::min(a.second, b.second)}; }
MaxMin e() { return {INT_MIN, INT_MAX}; }

int main() {
    Sum empty({});
    assert(empty.height() == 0 && empty.width() == 0 && empty.all_prod() == 0);
    Sum wide(0, (1 << 30) - 1);
    assert(wide.width() == (1 << 30) - 1 && wide.prod(0, 0, 0, wide.width()) == 0);
    Sum tall(3, 0);
    assert(tall.prod(0, 0, 3, 0) == 0 && tall.all_prod() == 0);
    Sum t(2, 3);
    t.set(0, 2, 1);
    t.set(1, 0, -5);
    t.set(0, 2, 7);
    assert(t.all_prod() == 2 && t.prod(0, 2, 2, 3) == 7);
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    t.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[0 0 7]\n[-5 0 0]\n");
#else
    assert(out.str().empty());
#endif

    // 代入で最大値と最小値の両方が入れ替わる。単位元と値の端点が一致してもよい。
    SegTree2D<MaxMin, op, e> edges(1, 2);
    assert(edges.all_prod() == e());
    edges.set(0, 0, {INT_MIN, INT_MIN});
    edges.set(0, 1, {3, 3});
    assert(edges.all_prod() == MaxMin(3, INT_MIN));
    edges.set(0, 0, {INT_MAX, INT_MAX});
    assert(edges.all_prod() == MaxMin(INT_MAX, 3));

    std::mt19937 gen(11297);
    auto draw = [&](int n) { return int(gen() % n); };
    for (int h = 1; h <= 13; ++h) {
        for (int w = 1; w <= 15; ++w) {
            std::vector a(h, std::vector<int>(w));
            std::vector b(h, std::vector<MaxMin>(w));
            int total = 0;
            for (int r = 0; r < h; ++r) {
                for (int c = 0; c < w; ++c) {
                    int x = draw(1000);
                    a[r][c] = x;
                    b[r][c] = {x, x};
                    total += x;
                }
            }
            Sum sum(a);
            Gcd gcd(a);
            SegTree2D<MaxMin, op, e> mm(b);
            assert(sum.height() == h && sum.width() == w && sum.all_prod() == total);
            for (int step = 0; step < 400; ++step) {
                if (step % 3 == 0) {
                    int r = draw(h), c = draw(w), x = draw(1000);
                    total += x - a[r][c];
                    a[r][c] = x;
                    sum.set(r, c, x);
                    gcd.set(r, c, x);
                    mm.set(r, c, {x, x});
                    assert(sum.get(r, c) == x && sum.all_prod() == total);
                }
                int r1 = draw(h + 1), c1 = draw(w + 1), r2 = draw(h + 1), c2 = draw(w + 1);
                if (r1 > r2) std::swap(r1, r2);
                if (c1 > c2) std::swap(c1, c2);
                int s = 0, g = 0, hi = INT_MIN, lo = INT_MAX;
                for (int r = r1; r < r2; ++r) {
                    for (int c = c1; c < c2; ++c) {
                        int x = a[r][c];
                        s += x;
                        g = std::gcd(g, x);
                        hi = std::max(hi, x);
                        lo = std::min(lo, x);
                    }
                }
                assert(sum.prod(r1, c1, r2, c2) == s);
                assert(gcd.prod(r1, c1, r2, c2) == g);
                assert(mm.prod(r1, c1, r2, c2) == MaxMin(hi, lo));
            }
        }
    }
}
