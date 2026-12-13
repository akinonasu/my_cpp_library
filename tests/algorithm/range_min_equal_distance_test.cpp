#include "algorithm/range_query/range_min_equal_distance.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <string>
#include <utility>
#include <vector>

struct Key {
    int x;
    bool operator<(const Key& b) const { return x < b.x; }
};

int main() {
    assert(range_min_equal_distance(std::vector<long>{1, 2}, {}).empty());
    assert((range_min_equal_distance(std::vector<int>{}, {{0, 0}}) == std::vector<int>{-1}));
    std::vector<long> v{LONG_MIN, LONG_MAX, 1, LONG_MIN, LONG_MAX, LONG_MAX};
    assert((range_min_equal_distance(v, {{0, 6}, {1, 5}, {1, 4}, {0, 4}, {0, 6}, {6, 6}}) ==
            std::vector<int>{1, 3, -1, 3, 1, -1}));
    assert((range_min_equal_distance(std::vector<std::string>{"ab", "", "ab"}, {{0, 3}}) ==
            std::vector<int>{2}));
    assert((range_min_equal_distance(std::vector<Key>{{2}, {1}, {1}}, {{0, 2}, {0, 3}}) ==
            std::vector<int>{-1, 1}));

    std::mt19937 rng(148024);
    for (int t = 0; t < 2000; ++t) {
        int n = int(rng() % 30);
        std::vector<int> a(n);
        for (int& x : a) x = int(rng() % (1 + t % 17)) - 4;
        std::vector<std::pair<int, int>> qs;
        for (int l = 0; l <= n; ++l)
            for (int r = l; r <= n; ++r) qs.emplace_back(l, r);
        std::shuffle(qs.begin(), qs.end(), rng);
        auto ans = range_min_equal_distance(a, qs);
        assert(ans.size() == qs.size());
        for (int k = 0; k < int(qs.size()); ++k) {
            auto [l, r] = qs[k];
            int best = n;
            for (int i = l; i < r; ++i)
                for (int j = i + 1; j < r; ++j)
                    if (a[i] == a[j]) best = std::min(best, j - i);
            assert(ans[k] == (best == n ? -1 : best));
        }
    }

    int n = 200'000;
    std::vector<int> a(n);
    std::vector<std::pair<int, int>> qs;
    for (int i = 0; i < n; ++i) {
        a[i] = i % (n / 2);
        qs.emplace_back(i, n);
    }
    auto ans = range_min_equal_distance(a, qs);
    for (int i = 0; i < n; ++i) assert(ans[i] == (i < n / 2 ? n / 2 : -1));
}
