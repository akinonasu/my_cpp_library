#include "data_structure/interval_map.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <string>
#include <tuple>
#include <vector>

using Run = std::tuple<long, long, int>;

std::vector<Run> collect(const IntervalMap<int>& m, long l, long r) {
    std::vector<Run> runs;
    m.for_each(l, r, [&](long a, long b, int x) { runs.emplace_back(a, b, x); });
    return runs;
}

std::vector<Run> naive(const std::vector<int>& v, int l, int r) {
    std::vector<Run> runs;
    while (l < r) {
        int i = l++;
        while (l < r && v[l] == v[i]) ++l;
        runs.emplace_back(i, l, v[i]);
    }
    return runs;
}

int main() {
    IntervalMap<int> empty(3, 3, 1);
    empty.assign(3, 3, 2, [](long, long, int) { assert(false); });
    assert(empty.interval_count() == 0 && collect(empty, 3, 3).empty());

    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    IntervalMap<int> big(lo, hi, 0);
    big.assign(lo, lo + 1, 1);
    big.assign(hi - 1, hi, 1);
    assert(big.get(lo) == 1 && big.get(hi - 1) == 1);
    assert((collect(big, lo, hi) == std::vector<Run>{{lo, lo + 1, 1}, {lo + 1, hi - 1, 0}, {hi - 1, hi, 1}}));
    big.assign(lo + 1, hi - 1, 1);
    assert(big.interval_count() == 1 && big.get(0) == 1);

    IntervalMap<std::string> labels(-1, 2, "a");
    labels.assign(0, 1, "b");
    assert(labels.get(-1) == "a" && labels.get(0) == "b" && labels.get(1) == "a");
    labels.dump();

    std::mt19937 rng(255);
    for (int n = 1; n <= 50; ++n) {
        std::vector<int> v(n);
        IntervalMap<int> m(0, n, 0);
        for (int t = 0; t < 500; ++t) {
            int l = int(rng() % (n + 1)), r = int(rng() % (n + 1)), x = int(rng() % 4);
            if (l > r) std::swap(l, r);
            std::vector<Run> old;
            m.assign(l, r, x, [&](long a, long b, int y) {
                assert(m.get(a) == y);
                old.emplace_back(a, b, y);
            });
            assert(old == naive(v, l, r));
            std::fill(v.begin() + l, v.begin() + r, x);
            for (int i = 0; i < n; ++i) assert(m.get(i) == v[i]);
            auto expected = naive(v, 0, n);
            assert(m.interval_count() == int(expected.size()));
            assert(collect(m, 0, n) == expected);
        }
    }
}
