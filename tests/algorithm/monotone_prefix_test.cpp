#include "algorithm/monotone_prefix.hpp"

#include <algorithm>
#include <cassert>
#include <functional>
#include <random>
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
    };

    check(0, {});
    check(5, {});
    check(0, {0, 0, 0});
    check(7, {7, 7});
    check(7, {0, 0});
    check(6, {6, 3, 3, 1, 0, 0});
    check(1, {1, 1, 0, 0, 0});
    check(100, {2});

    std::mt19937 rng(389);
    for (int t = 0; t < 1000; ++t) {
        int h = int(rng() % 50), w = int(rng() % 50);
        std::vector<int> lengths(h);
        for (int& k : lengths) k = int(rng() % (w + 1));
        std::sort(lengths.begin(), lengths.end(), std::greater<>());
        check(w, lengths);
    }
}
