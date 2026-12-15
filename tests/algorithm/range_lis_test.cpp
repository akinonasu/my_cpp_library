#include "algorithm/range_lis.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <string>
#include <utility>
#include <vector>

// 各区間を独立に取り出し、末尾の位置を状態にした二乗時間の DP と比較する。
template <class T>
int slow(const std::vector<T>& a, int l, int r, bool strict) {
    std::vector<int> dp(r - l, 1);
    int best = 0;
    for (int i = l; i < r; ++i) {
        for (int j = l; j < i; ++j) {
            if (strict ? a[j] < a[i] : !(a[i] < a[j]))
                dp[i - l] = std::max(dp[i - l], dp[j - l] + 1);
        }
        best = std::max(best, dp[i - l]);
    }
    return best;
}

template <class T>
void check(const std::vector<T>& a, std::mt19937& rng, bool strict = true) {
    int n = int(a.size());
    std::vector<std::pair<int, int>> queries{{0, n}};
    for (int l = 0; l <= n; ++l)
        for (int r = l; r <= n; ++r) queries.emplace_back(l, r);
    std::shuffle(queries.begin(), queries.end(), rng);
    auto ans = range_lis(a, queries, strict);
    assert(ans.size() == queries.size());
    for (int i = 0; i < int(queries.size()); ++i) {
        auto [l, r] = queries[i];
        assert(ans[i] == slow(a, l, r, strict));
    }
}

int main() {
    std::mt19937 rng(303448);
    assert(range_lis(std::vector<int>{1}, {}).empty());
    for (int n = 0; n <= 7; ++n) {
        std::vector<int> a(n);
        std::iota(a.begin(), a.end(), 0);
        do {
            check(a, rng);
        } while (std::next_permutation(a.begin(), a.end()));
    }
    for (bool strict : {true, false}) {
        check<long>({LONG_MAX, LONG_MIN, LONG_MIN, LONG_MAX, 0}, rng, strict);
        check<std::string>({"a", "", "b", "b", "ab"}, rng, strict);
        check(std::vector<int>(40, 3), rng, strict);
        for (int t = 0; t < 250; ++t) {
            std::vector<int> a(rng() % 35);
            for (int& x : a) x = int(rng() % (1 + t % 24)) - 10;
            check(a, rng, strict);
        }
    }

    // 境界をまたぐと値が下がる 2 本の昇順列。LIS は片側だけから取る。
    constexpr int n = 1025, cut = 513;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = (i + n - cut) % n;
    std::vector<std::pair<int, int>> queries;
    for (int l = 0; l <= cut; ++l)
        for (int r = cut; r <= n; ++r) queries.emplace_back(l, r);
    auto ans = range_lis(a, queries);
    for (int i = 0; i < int(queries.size()); ++i) {
        auto [l, r] = queries[i];
        assert(ans[i] == std::max(cut - l, r - cut));
    }
}
