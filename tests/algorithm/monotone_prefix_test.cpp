#include "algorithm/monotone_prefix.hpp"

#include <algorithm>
#include <cassert>
#include <functional>
#include <limits>
#include <memory>
#include <numeric>
#include <random>
#include <type_traits>
#include <vector>

int main() {
    auto check = [](int w, const std::vector<int>& lengths) {
        int h = int(lengths.size()), calls = 0, rows = 0;
        auto ok = [&](int x, int y) {
            assert(0 <= x && x < h && 0 <= y && y < w);
            ++calls;
            return y < lengths[x];
        };
        for_each_monotone_prefix(h, w, ok, [&](int x, int k) {
            assert(x == rows && x < h && k == lengths[x]);
            ++rows;
        });
        assert(rows == h && calls <= h + w);
        if (h == 0 || w == 0) assert(calls == 0);

        calls = 0;
        long expected = std::accumulate(lengths.begin(), lengths.end(), 0L);
        assert(count_monotone_prefix(h, w, ok) == expected);
        assert(calls <= h + w);
        if (h == 0 || w == 0) assert(calls == 0);
    };

    check(0, {});
    check(5, {});
    check(0, {0, 0, 0});
    check(7, {7, 7});
    check(7, {0, 0});
    check(6, {6, 3, 3, 1, 0, 0});
    check(1, {1, 1, 0, 0, 0});
    check(100, {2});

    auto all = [](int, int) { return true; };
    static_assert(std::is_same_v<decltype(count_monotone_prefix(0, 0, all)), long>);
    assert(count_monotone_prefix(50'000, 50'000, all) == 2'500'000'000L);
    constexpr int max_w = std::numeric_limits<int>::max();
    assert(count_monotone_prefix(2, max_w, all) == 2L * max_w);
    assert(count_monotone_prefix(2, 3, [p = std::make_unique<int>(2)](int i, int j) { return i + j < *p; }) == 3);

    std::mt19937 rng(389);
    for (int t = 0; t < 1000; ++t) {
        int h = int(rng() % 50), w = int(rng() % 50);
        std::vector<int> lengths(h);
        for (int& k : lengths) k = int(rng() % (w + 1));
        std::sort(lengths.begin(), lengths.end(), std::greater<>());
        check(w, lengths);
    }
}
