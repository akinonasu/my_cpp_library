#include "data_structure/compressed_multiset.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdint>
#include <iostream>
#include <random>
#include <sstream>
#include <vector>

int main() {
    CompressedMultiset empty({});
    assert(empty.size() == 0 && empty.count(0) == 0);
    assert(empty.sum_smallest(0) == 0 && empty.sum_largest(0) == 0);

    CompressedMultiset a({7, 2, -3, 7});
    a.add(7, 4);
    a.add(-3, 2);
    a.add(7, -1);
    assert(a.count(7) == 3 && a.count(2) == 0 && a.count(8) == 0 && a.count(-4) == 0);
    assert(a.sum_smallest(3) == 1 && a.sum_largest(4) == 18);
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    empty.dump();
    a.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[]\n[-3:2 7:3]\n");
#else
    assert(out.str().empty());
#endif

    CompressedMultiset big({LONG_MIN, LONG_MAX});
    big.add(LONG_MIN, LONG_MAX);
    assert(big.kth(LONG_MAX - 1) == LONG_MIN && big.count(LONG_MIN) == LONG_MAX);
    assert(big.sum_smallest(LONG_MAX) == __int128_t(LONG_MIN) * LONG_MAX);
    big.add(LONG_MIN, -LONG_MAX);
    big.add(LONG_MAX, LONG_MAX);
    assert(big.sum_largest(LONG_MAX) == __int128_t(LONG_MAX) * LONG_MAX);
    assert(big.sum_largest(1) == LONG_MAX && big.sum_largest(0) == 0);

    // 個数を変えるたび、実際に展開して並べた配列と全順位・全 k の和を照合。
    std::mt19937 rng(287);
    std::vector<long> xs{LONG_MIN, -10, -1, 0, 1, 5, 8, 100, LONG_MAX};
    CompressedMultiset s(xs);
    std::vector<long> v;
    for (int t = 0; t < 5000; ++t) {
        long x = xs[rng() % xs.size()];
        int c = rng() % 10;
        s.add(x, c - std::count(v.begin(), v.end(), x));
        std::erase(v, x);
        v.insert(v.end(), c, x);
        std::sort(v.begin(), v.end());
        int n = int(v.size());
        assert(s.size() == n && s.count(x) == c);
        __int128_t lo = 0, hi = 0;
        for (int k = 0; k <= n; ++k) {
            assert(s.sum_smallest(k) == lo && s.sum_largest(k) == hi);
            if (k == n) break;
            assert(s.kth(k) == v[k]);
            lo += v[k];
            hi += v[n - 1 - k];
        }
    }
}
