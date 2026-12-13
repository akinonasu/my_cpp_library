#include "algorithm/range_query/range_mode.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <string>
#include <utility>
#include <vector>

template <class T>
void check(const std::vector<T>& a) {
    int n = int(a.size());
    std::vector<std::pair<int, int>> q;
    for (int l = 0; l <= n; ++l)
        for (int r = l; r <= n; ++r) q.emplace_back(l, r);
    std::mt19937 rng(n);
    std::shuffle(q.begin(), q.end(), rng);
    q.push_back(q[0]);
    auto ans = range_mode(a, q);
    assert(ans.size() == q.size());
    for (int k = 0; k < int(q.size()); ++k) {
        auto [l, r] = q[k];
        int pos = -1, best = 0;
        for (int i = l; i < r; ++i) {
            int f = 0;
            for (int j = l; j < r; ++j)
                if (!(a[i] < a[j]) && !(a[j] < a[i])) ++f;
            if (f > best || (f == best && a[i] < a[pos])) pos = i, best = f;
        }
        assert(ans[k].index == pos && ans[k].frequency == best);
    }
}

struct Key {
    int val;
    bool operator<(Key b) const { return val < b.val; }
};

int main() {
    assert(range_mode(std::vector<int>{4, 5}, {}).empty());
    check<int>({});
    check<long>({LONG_MAX, LONG_MIN, 0, LONG_MIN, LONG_MAX, -1, 0});
    check<std::string>({"z", "b", "a", "z", "a"});
    check<Key>({{3}, {2}, {1}, {1}, {3}, {2}});
    check<bool>({true, false, true, true, false});
    std::mt19937 rng(43281);
    for (int trial = 0; trial < 1000; ++trial) {
        int n = rng() % 27, kinds = 1 + rng() % 31;
        std::vector<int> a(n);
        for (int& x : a) x = rng() % kinds;
        check(a);
    }

    constexpr int n = 200000;
    std::vector<int> a(n);
    std::iota(a.rbegin(), a.rend(), 0);
    std::vector<std::pair<int, int>> q;
    for (int i = 0; i < n; ++i) q.emplace_back(i / 2, i + 1);
    auto ans = range_mode(a, q);
    for (int i = 0; i < n; ++i) assert(ans[i].index == i && ans[i].frequency == 1);
    std::fill(a.begin(), a.end(), -1);
    auto same = range_mode(a, {{0, n}, {17, n}});
    assert(same[0].index == 0 && same[0].frequency == n);
    assert(same[1].index == 17 && same[1].frequency == n - 17);
}
