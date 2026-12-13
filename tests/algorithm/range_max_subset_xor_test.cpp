#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>
#include "algorithm/range_query/range_max_subset_xor.hpp"

template <class T>
void check(const std::vector<T>& a, std::mt19937_64& rng) {
    int n = int(a.size());
    std::vector<RangeSubsetXorQuery<T>> queries;
    for (int l = 0; l <= n; ++l)
        for (int r = l; r <= n; ++r) {
            queries.push_back({l, r});
            queries.push_back({l, r, T(rng() & std::numeric_limits<T>::max())});
        }
    std::shuffle(queries.begin(), queries.end(), rng);
    auto ans = range_max_subset_xor(a, queries);
    assert(ans.size() == queries.size());
    for (int j = 0; j < int(queries.size()); ++j) {
        auto [l, r, seed] = queries[j];
        T best = seed;
        for (int mask = 0; mask < (1 << (r - l)); ++mask) {
            T x = seed;
            for (int i = l; i < r; ++i)
                if ((mask >> (i - l)) & 1) x ^= a[i];
            best = std::max(best, x);
        }
        assert(ans[j] == best);
    }
}

int main() {
    std::mt19937_64 rng(230404);
    assert(range_max_subset_xor(std::vector<int>{0, 2}, {}).empty());
    check<int>({}, rng);
    check<int>({0, 1, 1, 0, 1}, rng);
    check<long>({LONG_MAX, 1, 0, 1L << 62}, rng);
    check<std::uint64_t>({UINT64_MAX, 1UL << 63, UINT64_MAX - 1, 3, 0}, rng);
    check<unsigned char>({0, 255, 1, 128, 127}, rng);
    for (int t = 0; t < 300; ++t) {
        std::vector<std::uint64_t> a(rng() % 11);
        for (auto& x : a) x = t & 1 ? rng() : rng() % 16;
        check(a, rng);
    }

    constexpr int n = 200000;
    std::vector<std::uint64_t> a(n);
    std::vector<RangeSubsetXorQuery<std::uint64_t>> queries;
    for (int i = 0; i < n; ++i) {
        a[i] = std::uint64_t(1) << (i % 64);
        queries.push_back({i, i + 1});
        if (i >= 63) queries.push_back({i - 63, i + 1});
    }
    auto ans = range_max_subset_xor(a, queries);
    int j = 0;
    for (int i = 0; i < n; ++i) {
        assert(ans[j++] == a[i]);
        if (i >= 63) assert(ans[j++] == UINT64_MAX);
    }
}
