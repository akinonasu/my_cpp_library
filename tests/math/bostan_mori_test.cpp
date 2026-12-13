#include "math/polynomial/bostan_mori.hpp"

#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <vector>

namespace {
constexpr int mod = 998244353;
int norm(long x) {
    x %= mod;
    return int(x < 0 ? x + mod : x);
}
int power(int a, long k) {
    int b = 1;
    for (; k; k >>= 1, a = norm(long(a) * a))
        if (k & 1) b = norm(long(b) * a);
    return b;
}
std::vector<int> divide(const std::vector<int>& p, const std::vector<int>& q, int n) {
    std::vector<int> a(n);
    int inverse = power(norm(q[0]), mod - 2);
    for (int i = 0; i < n; ++i) {
        int x = i < int(p.size()) ? norm(p[i]) : 0;
        for (int j = 1; j <= i && j < int(q.size()); ++j) x = norm(x - long(q[j]) * a[i - j]);
        a[i] = norm(long(x) * inverse);
    }
    return a;
}
} // namespace

int main() {
    assert(bostan_mori({}, {1}, LONG_MAX) == 0);
    assert(bostan_mori({1, 2, 3}, {2}, 2) == norm(3L * power(2, mod - 2)));
    assert(bostan_mori({1}, {1, -1}, LONG_MAX) == 1);
    assert(bostan_mori({INT_MIN}, {-1}, 0) == norm(-long(INT_MIN)));
    assert(linear_recurrence_nth({}, {}, LONG_MAX) == 0);
    assert(infer_linear_recurrence_nth({}, LONG_MAX) == 0);
    assert(infer_linear_recurrence_nth({0, 0, 0}, LONG_MAX) == 0);
    assert(infer_linear_recurrence_nth({0, -4}, 1) == mod - 4);
    assert(infer_linear_recurrence_nth({0, 1, 1, 2}, 10) == 55);
    assert(linear_recurrence_nth({1}, {7}, LONG_MAX) == power(7, LONG_MAX));

    std::mt19937 rng(17783);
    for (int s = 0; s < 1200; ++s) {
        int n = int(rng() % 240), a = 1 + int(rng() % 135), b = 1 + int(rng() % 135);
        std::vector<int> p(a), q(b);
        for (int& x : p) x = int(rng() % 201) - 100;
        for (int& x : q) x = int(rng() % 201) - 100;
        if (q[0] == 0) q[0] = 7;
        assert(bostan_mori(p, q, n) == divide(p, q, n + 1).back());
    }
    for (int s = 0; s < 800; ++s) {
        int d = 1 + int(rng() % 44), n = 100 + int(rng() % 120);
        std::vector<int> c(d), initial(d), a(n + 1);
        for (int& x : c) x = int(rng() % 17) - 8;
        for (int i = 0; i < d; ++i) {
            initial[i] = int(rng() % 21) - 10;
            a[i] = norm(initial[i]);
        }
        for (int i = d; i <= n; ++i)
            for (int j = 0; j < d; ++j) a[i] = norm(a[i] + long(c[j]) * a[i - j - 1]);
        assert(linear_recurrence_nth(initial, c, n) == a[n]);
        assert(infer_linear_recurrence_nth({a.begin(), a.begin() + 2 * d}, n) == a[n]);
    }
    // NTT 側でも添字 LONG_MAX と、入力が高次だが結果が単純な場合を確認する。
    std::vector<int> p(257), q(258);
    std::iota(p.begin(), p.end(), 1);
    q[0] = p[0];
    for (int i = 1; i < 257; ++i) q[i] = p[i] - p[i - 1];
    q[257] = -p.back();
    assert(bostan_mori(p, q, LONG_MAX) == 1);
}
