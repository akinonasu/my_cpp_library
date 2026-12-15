#include "math/large_factorial.hpp"

#include <cassert>
#include <limits>
#include <random>

int main() {
    constexpr int p = 998244353;
    assert(large_factorial(0) == 1);
    assert(large_factorial(1) == 1);
    assert(large_factorial(p - 1) == -1);
    assert(large_factorial(p - 2) == 1);
    assert(large_factorial(p) == 0);
    assert(large_factorial(std::numeric_limits<long>::max()) == 0);

    // 直接掛けた階乗と、両端のブロック境界の前後で照合する。
    long fact = 1;
    for (int i = 1; i <= 100000; ++i) {
        fact = fact * i % p;
        int r = i % 4096;
        if (r <= 1 || r == 4095 || i % 257 == 0) {
            assert(large_factorial(i) == fact);
            assert(large_factorial(p - 1 - i) * fact == (i % 2 ? 1 : -1));
        }
    }

    // 表の最終項と反転の切替点。期待値は 1 からの逐次積で求めた。
    assert(large_factorial(100000000) == 808258749);
    assert(large_factorial(p / 2 - 1) == 173167436);
    assert(large_factorial(p / 2) == 911660635);
    assert(large_factorial(p / 2 + 1) == 954952494);
    std::mt19937 rng(9461);
    for (int i = 0; i < 250; ++i) {
        int n = rng() % (p - 1);
        assert(large_factorial(n + 1) == large_factorial(n) * (n + 1));
    }
}
