#include "algorithm/range_query/range_mex.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdint>
#include <numeric>
#include <random>
#include <set>
#include <utility>
#include <vector>

int main() {
    assert(range_mex(std::vector<long>{}, {}).empty());
    assert((range_mex(std::vector<long>{}, {{0, 0}, {0, 0}}) == std::vector{0, 0}));
    assert((range_mex(std::vector{LONG_MIN, 0L, 2L, 1L, 1L, LONG_MAX},
                      {{1, 4}, {2, 5}, {0, 6}, {2, 2}, {1, 4}}) == std::vector{3, 0, 3, 0, 3}));
    assert((range_mex(std::vector{0ULL, ULLONG_MAX, 1ULL}, {{0, 3}}) == std::vector{2}));
    assert(range_mex(std::vector<bool>{true, false}, {{0, 2}})[0] == 2);
    std::vector<unsigned char> bytes(256);
    std::iota(bytes.begin(), bytes.end(), 0);
    assert(range_mex(bytes, {{0, 256}})[0] == 256);
    __int128_t big = __int128_t(1) << 64;
    assert(range_mex(std::vector<__int128_t>{big, -big, 1}, {{0, 3}})[0] == 0);

    std::mt19937 rng(54017);
    for (int t = 0; t < 2000; ++t) {
        int n = int(rng() % 31);
        std::vector<int> a(n);
        if (t % 2 == 0) {
            std::iota(a.begin(), a.end(), 0);
            std::shuffle(a.begin(), a.end(), rng);
        } else {
            for (int& x : a) x = int(rng() % 19) - 3;
        }
        std::vector<std::pair<int, int>> qs;
        for (int l = 0; l <= n; ++l)
            for (int r = l; r <= n; ++r) qs.emplace_back(l, r);
        std::shuffle(qs.begin(), qs.end(), rng);
        auto ans = range_mex(a, qs);
        assert(ans.size() == qs.size());
        for (int i = 0; i < int(qs.size()); ++i) {
            auto [l, r] = qs[i];
            std::set<int> found(a.begin() + l, a.begin() + r);
            int mex = 0;
            while (found.contains(mex)) ++mex;
            assert(ans[i] == mex);
        }
    }
    int n = 200'000;
    std::vector<int> a(n);
    std::iota(a.begin(), a.end(), 0);
    std::vector<std::pair<int, int>> qs{{0, n}, {1, n}, {0, n - 1}};
    for (int i = 0; i < n; ++i) qs.emplace_back(i, i + 1);
    auto ans = range_mex(a, qs);
    assert(ans[0] == n && ans[1] == 0 && ans[2] == n - 1);
    for (int i = 0; i < n; ++i) assert(ans[i + 3] == (i == 0 ? 1 : 0));
}
