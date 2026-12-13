#include "algorithm/range_query/range_inversions.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <string>
#include <utility>
#include <vector>

template <class T>
void check(const std::vector<T>& a, std::mt19937& rng) {
    int n = int(a.size());
    std::vector<std::pair<int, int>> queries;
    for (int l = 0; l <= n; ++l)
        for (int r = l; r <= n; ++r) queries.emplace_back(l, r);
    queries.emplace_back(0, n);
    std::shuffle(queries.begin(), queries.end(), rng);
    auto ans = range_inversions(a, queries);
    assert(ans.size() == queries.size());
    for (int k = 0; k < int(queries.size()); ++k) {
        auto [l, r] = queries[k];
        long count = 0;
        for (int i = l; i < r; ++i)
            for (int j = i + 1; j < r; ++j) count += a[j] < a[i];
        assert(ans[k] == count);
    }
}

struct Key {
    int x;
    bool operator<(const Key& other) const { return x < other.x; }
};

int main() {
    std::mt19937 rng(239477);
    assert(range_inversions(std::vector<int>{1, 2}, {}).empty());
    check<int>({}, rng);
    check<long>({LONG_MIN, LONG_MAX, -1, 0, LONG_MIN, LONG_MAX}, rng);
    check<unsigned long long>({ULLONG_MAX, 0, ULLONG_MAX, 4}, rng);
    check<std::string>({"", "ab", "a", "ab", ""}, rng);
    check<Key>({{4}, {1}, {4}, {2}, {1}}, rng);
    for (int t = 0; t < 1000; ++t) {
        std::vector<int> a(rng() % 28);
        for (int& x : a) x = int(rng() % (1 + t % 30)) - 10;
        check(a, rng);
    }

    // 32 bit を超える転倒数。左右のどちらからも伸縮させる。
    constexpr int n = 200000;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = n - i;
    std::vector<std::pair<int, int>> queries{{0, n}, {0, 0}, {n, n}, {n, n}};
    for (int i = 0; i < n; ++i) queries.emplace_back(i, n);
    auto ans = range_inversions(a, queries);
    for (int i = 0; i < int(queries.size()); ++i) {
        auto [l, r] = queries[i];
        assert(ans[i] == long(r - l) * (r - l - 1) / 2);
    }
}
