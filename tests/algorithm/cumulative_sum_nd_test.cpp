#include "algorithm/cumulative_sum_nd.hpp"

#include <array>
#include <cassert>
#include <climits>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

// 全点に書き込んでから、空箱を含むすべての箱を単純な点の走査と照合する。
template <int D>
void check(const std::array<int, D>& shape) {
    using Index = std::array<int, D>;
    CumulativeSumND<D> a(shape);
    std::vector<std::pair<Index, long>> points;
    int size = 1;
    for (int n : shape) size *= n;
    for (int i = 0; i < size; ++i) {
        Index p;
        int x = i;
        for (int d = 0; d < D; ++d) {
            p[d] = x % shape[d];
            x /= shape[d];
        }
        long value = ((i * 73 + 13) % 101 - 50) * 1000000000L;
        a.add(p, -5);
        a.set(p, value);
        a.add(p, i);
        points.emplace_back(p, value + i);
    }
    a.build();
    for (const auto& [p, x] : points) assert(a.get(p) == x);

    Index lo{}, hi{};
    auto visit = [&](auto&& self, int d) -> void {
        if (d == D) {
            long expected = 0;
            for (const auto& [p, x] : points) {
                bool inside = true;
                for (int k = 0; k < D; ++k)
                    if (p[k] < lo[k] || hi[k] <= p[k]) inside = false;
                if (inside) expected += x;
            }
            assert(a.sum(lo, hi) == expected);
            return;
        }
        for (lo[d] = 0; lo[d] <= shape[d]; ++lo[d])
            for (hi[d] = lo[d]; hi[d] <= shape[d]; ++hi[d]) self(self, d + 1);
    };
    visit(visit, 0);
}

struct Value {
    long x = 0;
    void operator+=(Value b) { x += b.x; }
    void operator-=(Value b) { x -= b.x; }
};

int main() {
    check<1>({0});
    check<1>({1});
    check<1>({10});
    check<2>({3, 5});
    check<3>({3, 0, 2});
    check<3>({2, 3, 4});
    check<4>({3, 1, 2, 4});
    check<6>({2, 2, 2, 2, 2, 2});

    // 空なら他の辺が大きくても確保不要。非空で番兵込みの積が収まらない場合は拒否。
    CumulativeSumND<4> empty({0, INT_MAX, INT_MAX, INT_MAX});
    empty.build();
    assert(empty.sum({}, {0, INT_MAX, INT_MAX, INT_MAX}) == 0);
    CumulativeSumND<65>::Index shape;
    shape.fill(1);
    try {
        CumulativeSumND<65> too_large(shape);
        assert(false);
    } catch (const std::length_error&) {
    }

    CumulativeSumND<2, int> a({2, 3});
    a.add({0, 1}, -3);
    a.add({1, 2}, 8);
    CumulativeSumND<1, Value> b({2});
    b.add({1}, {-9});
    b.build();
    assert(b.get({1}).x == -9);

    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    a.dump();
    a.build();
    a.dump();
    b.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "CumulativeSumND (shape=[2 3], built=0)\n[0 -3 0]\n[0 0 8]\n"
                        "CumulativeSumND (shape=[2 3], built=1)\n[0 -3 0]\n[0 0 8]\n"
                        "CumulativeSumND (shape=[2], built=1)\n");
#else
    assert(out.str().empty());
#endif
}
