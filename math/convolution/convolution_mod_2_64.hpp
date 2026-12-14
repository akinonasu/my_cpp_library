#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <vector>
#include "convolution_mod.hpp"

// 係数を 2^64 で割った余りで多項式の積を返す。片方が空なら空配列。
// 結果の長さ n = |a|+|b|-1 は 2^22 以下。時間 O(n log(n+1))、追加空間 O(n)。
inline std::vector<std::uint64_t> convolution_mod_2_64(const std::vector<std::uint64_t>& a, const std::vector<std::uint64_t>& b) {
    if (a.empty() || b.empty()) return {};
    assert(a.size() + b.size() - 1 <= (1 << 22));
    int n = int(a.size() + b.size() - 1);
    // 5 素数の変換コストが大きいので、短い方が 1024 項以下なら直接計算する。
    if (std::min(a.size(), b.size()) <= 1024) {
        std::vector<std::uint64_t> c(n);
        for (int i = 0; i < int(a.size()); ++i)
            for (int j = 0; j < int(b.size()); ++j) c[i + j] += a[i] * b[j];
        return c;
    }

    int size = int(std::bit_ceil(unsigned(n)));
    std::vector<__uint128_t> acc(n);
    // 既に復元した値に、今までの法の積 product の倍数を加えて次の法にも合わせる。
    auto extend = [&]<int p, int root, __uint128_t product>() {
        std::vector<int> x(size), y(size);
        for (int i = 0; i < int(a.size()); ++i) x[i] = int(a[i] % p);
        for (int i = 0; i < int(b.size()); ++i) y[i] = int(b[i] % p);
        internal::convolution_mod_ntt<p, root>(x, false);
        internal::convolution_mod_ntt<p, root>(y, false);
        for (int i = 0; i < size; ++i) x[i] = int(long(x[i]) * y[i] % p);
        internal::convolution_mod_ntt<p, root>(x, true);

        constexpr long inv = internal::convolution_mod_power<p>(product % p, p - 2);
        for (int i = 0; i < n; ++i) {
            long t = (x[i] + p - long(acc[i] % p)) * inv % p;
            acc[i] += product * t;
        }
    };

    // 各素数は 2^30 未満、5 個の積は 2^149 より大きい。各係数は 2^21 × 2^128 未満。
    // 4 個目までの復元値は 128 bit に収まり、最後は下位 64 bit しか使わない。
    constexpr int p = 998244353, q = 985661441, r = 943718401, s = 935329793, t = 918552577;
    constexpr __uint128_t pq = __uint128_t(p) * q;
    extend.template operator()<p, 3, 1>();
    extend.template operator()<q, 3, p>();
    extend.template operator()<r, 7, pq>();
    extend.template operator()<s, 3, pq * r>();
    extend.template operator()<t, 5, pq * r * s>();
    return std::vector<std::uint64_t>(acc.begin(), acc.end());
}
