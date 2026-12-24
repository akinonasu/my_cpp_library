#include "math/count_unbounded_sum.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <type_traits>
#include <vector>

namespace {
constexpr int mod = 998244353;

int dp_count(const std::vector<int>& weights, int target) {
    std::vector<int> dp(target + 1);
    dp[0] = 1;
    for (int w : weights) {
        for (int s = w; s <= target; ++s) {
            dp[s] += dp[s - w];
            if (dp[s] >= mod) dp[s] -= mod;
        }
    }
    return dp[target];
}

// 変数の値をすべて列挙する。小さい目標・変数数のみ。
int brute_count(const std::vector<int>& weights, int i, int target) {
    if (i == int(weights.size())) return target == 0;
    int ans = 0;
    for (int rest = target; rest >= 0; rest -= weights[i])
        ans += brute_count(weights, i + 1, rest);
    return ans;
}
} // namespace

int main() {
    static_assert(std::is_same_v<decltype(count_unbounded_sum({}, 0)), int>);
    assert(count_unbounded_sum({}, 0) == 1);
    assert(count_unbounded_sum({}, 1) == 0);
    assert(count_unbounded_sum({}, LONG_MAX) == 0);
    assert(count_unbounded_sum({1, 2}, LONG_MIN) == 0);
    assert(count_unbounded_sum({INT_MAX}, 0) == 1);
    assert(count_unbounded_sum({1, 2}, 3) == 2);
    assert(count_unbounded_sum({2, 2}, 4) == 3);
    assert(count_unbounded_sum({2, 4}, 5) == 0);
    assert(count_unbounded_sum({INT_MAX, INT_MAX - 1}, 7) == 0);
    assert(count_unbounded_sum({2, INT_MAX}, 8) == 1);
    assert(count_unbounded_sum({INT_MAX, INT_MAX}, 2L * INT_MAX) == 3);
    assert(count_unbounded_sum({INT_MAX, INT_MAX}, 2L * INT_MAX + 1) == 0);
    assert(count_unbounded_sum({INT_MAX}, LONG_MAX) == 0);

    // 同じ重み 1 で 2・3 変数の解の組数。LONG_MAX に直接 1・2 を足さない。
    long a = (LONG_MAX % mod + 1) % mod;
    long b = (LONG_MAX % mod + 2) % mod;
    assert(count_unbounded_sum({1, 1}, LONG_MAX) == a);
    assert(count_unbounded_sum({1, 1, 1}, LONG_MAX) == a * b % mod * ((mod + 1) / 2) % mod);
    assert(count_unbounded_sum({2, 2}, LONG_MAX - 1) == (LONG_MAX / 2 % mod + 1) % mod);
    assert(count_unbounded_sum({1}, LONG_MAX) == 1);

    std::mt19937 rng(198436);
    for (int i = 0; i < 800; ++i) {
        int n = int(rng() % 11), target = int(rng() % 101);
        std::vector<int> weights(n);
        for (int& w : weights) w = rng() % 8 == 0 ? INT_MAX : int(rng() % 25) + 1;
        assert(count_unbounded_sum(weights, target) == dp_count(weights, target));
    }
    for (int i = 0; i < 300; ++i) {
        int n = int(rng() % 6), target = int(rng() % 13);
        std::vector<int> weights(n);
        for (int& w : weights) w = int(rng() % 6) + 1;
        assert(count_unbounded_sum(weights, target) == brute_count(weights, 0, target));
    }
    std::vector<int> weights(100);
    for (int& w : weights) w = int(rng() % 100) + 1;
    assert(count_unbounded_sum(weights, 10'000) == dp_count(weights, 10'000));
}
