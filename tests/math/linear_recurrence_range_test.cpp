#include "math/polynomial/linear_recurrence_range.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <vector>

namespace {
constexpr int mod = 998244353;

int norm(long x) {
    x %= mod;
    return int(x < 0 ? x + mod : x);
}

// 初期値から一項ずつ進める。
std::vector<int> naive(std::vector<int> a, const std::vector<int>& c, int k, int m) {
    int d = int(c.size());
    for (int& x : a) x = norm(x);
    for (int i = d; i < k + m; ++i) {
        int x = 0;
        for (int j = 0; j < d; ++j) x = norm(x + long(a[i - 1 - j]) * c[j]);
        a.push_back(x);
    }
    return {a.begin() + k, a.begin() + k + m};
}
} // namespace

int main() {
    assert(linear_recurrence_range({}, {}, LONG_MAX, 4) == std::vector<int>(4));
    assert(linear_recurrence_range({7}, {-1}, LONG_MAX, 0).empty());
    assert(linear_recurrence_range({7}, {-1}, LONG_MAX, 3) == std::vector<int>({mod - 7, 7, mod - 7}));
    assert(linear_recurrence_range({0, 1}, {1, 1}, 10, 4) == std::vector<int>({55, 89, 144, 233}));
    assert(linear_recurrence_range({INT_MIN, -1}, {INT_MIN, INT_MAX}, 0, 31) == naive({INT_MIN, -1}, {INT_MIN, INT_MAX}, 0, 31));
    std::mt19937 rng(651668);
    for (int trial = 0; trial < 1000; ++trial) {
        int d = 1 + int(rng() % 80), k = int(rng() % 120), m = int(rng() % 130);
        std::vector<int> a(d), c(d);
        for (int& x : a) x = int(rng());
        for (int& x : c) x = int(rng());
        if (trial % 3 == 0) c.resize(int(rng() % d));
        c.resize(d);
        assert(linear_recurrence_range(a, c, k, m) == naive(a, c, k, m));
    }
    // 周期 d の数列を使い、開始位置と長さの和が long を超える場合も照合。
    for (int d : {1, 2, 3, 31, 32, 33, 127, 128, 129}) {
        std::vector<int> a(d), c(d);
        for (int& x : a) x = int(rng() % mod);
        c.back() = 1;
        for (int m : {1, 2, 3, 511}) {
            auto b = linear_recurrence_range(a, c, LONG_MAX, m);
            for (int i = 0; i < m; ++i) assert(b[i] == a[(LONG_MAX % d + i) % d]);
        }
    }
}
