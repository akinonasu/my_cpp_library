#include "data_structure/range_linear_add_range_min.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <vector>

int main() {
    constexpr long lo = std::numeric_limits<long>::min();
    constexpr long hi = std::numeric_limits<long>::max();
    RangeLinearAddRangeMin empty({});
    empty.apply(0, 0, hi, lo);
    assert(empty.prod(0, 0) == hi);

    // 要素値は long のままでも、遅延した傾きや計算途中の積は long を超える。
    RangeLinearAddRangeMin wide({lo, lo});
    wide.apply(0, 2, hi, 0);
    wide.apply(0, 2, hi, 0);
    assert(wide.prod(0, 2) == lo && wide.get(1) == hi - 1);
    wide.apply(1, 2, -hi, 0);
    assert(wide.get(1) == -1);
    RangeLinearAddRangeMin extreme({hi, 0, -hi, -hi, lo, hi, lo, hi, 0});
    extreme.apply(0, 4, hi, -hi);
    assert(extreme.prod(0, 4) == 0 && extreme.get(3) == hi);
    assert(extreme.prod(1, 8) == lo);
    extreme.apply(2, 3, hi, -hi);
    assert(extreme.prod(2, 4) == hi);

    std::mt19937 rng(123456);
    for (int n : {1, 2, 3, 4, 7, 15, 16, 17, 36, 63, 99, 240, 500}) {
        std::vector<long> a(n);
        for (int i = 0; i < n; ++i) a[i] = long(i) * i;
        RangeLinearAddRangeMin seg(a);
        for (int q = 0; q < 4000; ++q) {
            int l = int(rng() % (n + 1)), r = int(rng() % (n + 1));
            if (l > r) std::swap(l, r);
            if (q % 11 == 0) l = 0, r = n;
            if (rng() % 2 == 0) {
                long b = int(rng() % 199) - 99, c = int(rng() % 19999999) - 9999999;
                seg.apply(l, r, b, c);
                for (int i = l; i < r; ++i) a[i] += b * i + c;
            } else {
                long want = l == r ? hi : *std::min_element(a.begin() + l, a.begin() + r);
                assert(seg.prod(l, r) == want);
            }
            int i = int(rng() % n);
            assert(seg.get(i) == a[i]);
        }
    }

    RangeLinearAddRangeMin seg({8, -2, 0, 6});
    seg.apply(0, 4, 2, -1);
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    seg.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[7 -1 3 11]\n");
#else
    assert(out.str().empty());
#endif
}
