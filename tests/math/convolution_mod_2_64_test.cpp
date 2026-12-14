#include "math/convolution/convolution_mod_2_64.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

using U64 = std::uint64_t;

void check(const std::vector<U64>& a, const std::vector<U64>& b) {
    int n = int(a.size()), m = int(b.size());
    std::vector<U64> expected(n && m ? n + m - 1 : 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) expected[i + j] = U64(__uint128_t(a[i]) * b[j] + expected[i + j]);
    assert(convolution_mod_2_64(a, b) == expected);
}

int main() {
    constexpr U64 hi = std::numeric_limits<U64>::max();
    check({}, {});
    check({}, {1});
    check({1}, {});
    check({hi, 1}, {hi, 1});
    check({U64(1) << 63, hi}, {hi, U64(1) << 63});
    std::mt19937_64 rng(379388);
    for (int rep = 0; rep < 256; ++rep) {
        std::vector<U64> a(rng() % 120), b(rng() % 120);
        for (auto& x : a) x = rng();
        for (auto& x : b) x = rng();
        check(a, b);
    }
    // 直接計算と NTT の境界、最大係数が 128 bit を超える場合も確認する。
    for (int n : {1024, 1025, 2049}) {
        std::vector<U64> a(n, hi), b(1025, hi);
        check(a, b);
        for (auto& x : a) x = rng();
        for (auto& x : b) x = rng();
        check(a, b);
    }
}
