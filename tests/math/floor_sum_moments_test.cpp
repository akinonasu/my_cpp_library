#include "math/floor_sum_moments.hpp"

#include <cassert>
#include <climits>
#include <cstdint>
#include <random>

int main() {
    using I = __int128_t;
    auto check = [](long n, long m, long a, long b) {
        I sum = 0, weighted = 0, square = 0;
        for (long i = 0; i < n; ++i) {
            I v = I(a) * i + b;
            I y = v < 0 ? -((-v + m - 1) / m) : v / m;
            sum += y;
            weighted += i * y;
            square += y * y;
        }
        auto f = floor_sum_moments(n, m, a, b);
        assert(f.sum == sum && f.weighted_sum == weighted && f.square_sum == square);
    };
    for (int n = 0; n <= 16; ++n) {
        for (int m = 1; m <= 12; ++m) {
            for (int a = -20; a <= 20; ++a) {
                for (int b = -20; b <= 20; ++b) check(n, m, a, b);
            }
        }
    }
    std::mt19937_64 rng(402);
    for (int i = 0; i < 10000; ++i) {
        long a = long(rng()), b = long(rng());
        long m = 1024 + long(rng() % (LONG_MAX - 1023));
        check(long(rng() % 65), m, a, b);
    }
    check(0, 1, LONG_MIN, LONG_MAX);
    check(1, 1, LONG_MIN, LONG_MIN);
    check(2, 1, LONG_MIN, LONG_MAX);
    check(3, 1, LONG_MAX, -LONG_MAX);
    check(3, LONG_MAX, LONG_MAX - 1, LONG_MAX - 1);
    check(64, 1024, LONG_MIN, LONG_MIN);

    // 負の傾きの正規化で現れる Σi² は 128 bit を超えるが、実際の商は先頭以外すべて -1。
    auto [s, w, q] = floor_sum_moments(LONG_MAX, LONG_MAX, -1, 0);
    assert(s == 1 - LONG_MAX && w == -I(LONG_MAX) * (LONG_MAX - 1) / 2 && q == LONG_MAX - 1);

    // 商が i の場合。二乗和の分子を先に掛け合わせると 128 bit を超える。
    constexpr long n = 6'000'000'000'000;
    auto f = floor_sum_moments(n, 1, 1, 0);
    assert(f.sum == I(n) * (n - 1) / 2);
    assert(f.square_sum == I(n / 6) * (n - 1) * (2 * n - 1) && f.weighted_sum == f.square_sum);
}
