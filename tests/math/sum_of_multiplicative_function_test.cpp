#include "math/sum_of_multiplicative_function.hpp"

#include <cassert>
#include <random>
#include "math/modint.hpp"

// 各整数を独立に試し割りし、素数冪の値の積を足し合わせる。
template <class T, class F>
void check(int n, T a, T b, F f) {
    T total = 0;
    for (int x = 1; x <= n; ++x) {
        int r = x;
        T value = 1;
        for (int p = 2; p * p <= r; ++p) {
            if (r % p) continue;
            int e = 0;
            while (r % p == 0) {
                r /= p;
                ++e;
            }
            value *= f(p, e);
        }
        if (r > 1) value *= f(r, 1);
        total += value;
    }
    auto power = [&](int p, int e) {
        assert(e >= 2);
        return f(p, e);
    };
    assert(sum_of_multiplicative_function(n, a, b, power) == total);
}

int main() {
    using Mint = StaticModInt<469762049>;
    std::mt19937 rng(20261215);
    for (int n = 0; n <= 500; ++n) {
        Mint a = rng(), b = rng();
        check(n, a, b, [&](int p, int e) { return a * e + b * p; });
    }
    for (int n : {1, 2, 3, 4, 8, 9, 25, 125, 625, 9999, 10000, 10001, 65536}) {
        check(n, Mint(-1), Mint(-1), [](int p, int e) { return Mint(-e - p); });
        // 素数上で 0 でも、素数冪上の値は 0 とは限らない。
        check(n, 0L, 0L, [](int, int e) { return long(e - 1); });
        // 2 で割れない法、かつ e >= 2 で任意の式を使う。
        using R = StaticModInt<12>;
        check(n, R(1), R(1), [](int p, int e) { return R(p) + e * e; });
    }
    // 約数の個数の総和を、約数 d の倍数が n/d 個あることから求める。
    constexpr int n = 1'000'000;
    long expected = 0;
    for (int d = 1; d <= n; ++d) expected += n / d;
    assert(sum_of_multiplicative_function(n, 2L, 0L, [](int, int e) { return e + 1; }) == expected);
}
