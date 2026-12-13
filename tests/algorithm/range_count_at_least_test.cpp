#include <algorithm>
#include <cassert>
#include <climits>
#include <map>
#include <random>
#include <string>
#include <utility>
#include <vector>
#include "algorithm/range_query/range_count_at_least.hpp"

template <class T>
void check(const std::vector<T>& a, std::mt19937& rng) {
    int n = int(a.size());
    std::vector<std::pair<int, int>> queries;
    for (int l = 0; l <= n; ++l)
        for (int r = l; r <= n; ++r) queries.emplace_back(l, r);
    queries.emplace_back(0, n);
    std::shuffle(queries.begin(), queries.end(), rng);
    for (int k : {1, 2, 3, 1 + int(rng() % (n + 1)), std::max(1, n), INT_MAX}) {
        auto ans = range_count_at_least(a, queries, k);
        assert(ans.size() == queries.size());
        for (int j = 0; j < int(queries.size()); ++j) {
            auto [l, r] = queries[j];
            std::map<T, int> freq;
            int count = 0;
            for (int i = l; i < r; ++i)
                if (++freq[a[i]] == k) ++count;
            assert(ans[j] == count);
        }
    }
}

struct Key {
    int x;
    bool operator<(const Key& b) const { return x < b.x; }
};

int main() {
    std::mt19937 rng(192233);
    assert(range_count_at_least(std::vector<int>{1}, {}, 1).empty());
    check<int>({}, rng);
    check<long>({LONG_MIN, LONG_MAX, LONG_MIN, 0, LONG_MAX}, rng);
    check<Key>({{1}, {3}, {1}, {1}, {2}}, rng);
    check<std::string>({"", "abc", "a", "", "abc", ""}, rng);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> a(rng() % 20);
        for (int& x : a) x = int(rng() % (1 + t % 12)) - 6;
        check(a, rng);
    }

    constexpr int n = 200000;
    std::vector<int> a(n);
    std::vector<std::pair<int, int>> queries;
    for (int i = 0; i < n; ++i) {
        a[i] = i % 1000;
        queries.emplace_back(i, n);
    }
    auto ans = range_count_at_least(a, queries, 100);
    for (int i = 0; i < n; ++i) assert(ans[i] == std::clamp(n - i - 99000, 0, 1000));
}
