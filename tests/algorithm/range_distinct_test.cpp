#include "algorithm/range_query/range_distinct.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <set>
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
    auto ans = range_distinct(a, queries);
    assert(ans.size() == queries.size());
    for (int i = 0; i < int(queries.size()); ++i) {
        auto [l, r] = queries[i];
        std::set<T> seen(a.begin() + l, a.begin() + r);
        assert(ans[i] == int(seen.size()));
    }
}

struct Key {
    int x;
    bool operator<(const Key& other) const { return x < other.x; }
};

int main() {
    std::mt19937 rng(12032);
    assert(range_distinct(std::vector<int>{1, 2}, {}).empty());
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

    constexpr int n = 200000;
    std::vector<int> a(n);
    std::vector<std::pair<int, int>> queries;
    for (int i = 0; i < n; ++i) {
        a[i] = i % 10003;
        queries.emplace_back(i, n);
    }
    auto ans = range_distinct(a, queries);
    for (int i = 0; i < n; ++i) assert(ans[i] == std::min(10003, n - i));
}
