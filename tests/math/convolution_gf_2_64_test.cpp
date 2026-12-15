#include "math/convolution/convolution_gf_2_64.hpp"

#include <cassert>
#include <cstdint>
#include <random>
#include <vector>

using U = std::uint64_t;

// 桁上がりなしの積を 128 bit で求めた後、既約多項式で割る。
U product(U a, U b) {
    __uint128_t v = 0;
    for (int i = 0; i < 64; ++i)
        if (b >> i & 1) v ^= __uint128_t(a) << i;
    constexpr __uint128_t p = (__uint128_t(1) << 64) | 0x1b;
    for (int i = 126; i >= 64; --i)
        if (v >> i & 1) v ^= p << (i - 64);
    return U(v);
}

void check(const std::vector<U>& a, const std::vector<U>& b) {
    int n = int(a.size()), m = int(b.size());
    std::vector<U> expected(n && m ? n + m - 1 : 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) expected[i + j] ^= product(a[i], b[j]);
    assert(convolution_gf_2_64(a, b) == expected);
}

int main() {
    check({}, {});
    check({}, {1});
    check({0}, {});
    check({U(1) << 63}, {2});
    check({1, 1}, {1, 1});
    check(std::vector<U>(65, ~U(0)), std::vector<U>(65, ~U(0)));
    check(std::vector<U>(100), std::vector<U>(33, 1));
    std::mt19937_64 rng(64721);
    // 命令が使える環境でも、移植用の乗算を検証する。
    for (int i = 0; i < 4096; ++i) {
        U a = rng(), b = rng();
        assert(internal::gf64_mul(a, b) == product(a, b));
    }
    auto random_vector = [&](int n) {
        std::vector<U> a(n);
        for (auto& x : a) x = rng();
        return a;
    };
    for (int i = 0; i < 100; ++i) check(random_vector(rng() % 80), random_vector(rng() % 80));
    // 直接計算の境界と、結果の長さが 2 冪の前後になる場合。
    for (int m : {16, 17})
        for (int n : {255, 256, 257, 1024, 1025}) check(random_vector(n - m + 1), random_vector(m));
}
