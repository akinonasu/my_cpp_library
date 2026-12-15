#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <vector>
#if defined(__x86_64__) && defined(__GNUC__)
#include <wmmintrin.h>
#endif

namespace internal {
inline std::uint64_t gf64_mul(std::uint64_t a, std::uint64_t b) {
    std::uint64_t r = 0;
    while (b) {
        r ^= a & -(b & 1);
        a = (a << 1) ^ (0x1b & -(a >> 63));
        b >>= 1;
    }
    return r;
}

#if defined(__x86_64__) && defined(__GNUC__)
__attribute__((target("pclmul"))) inline std::uint64_t gf64_mul_pclmul(std::uint64_t a, std::uint64_t b) {
    // 桁上がりのない積の上位 64 bit を 0x1b 倍して下位に戻す。2 回で収まる。
    auto p = _mm_cvtsi64_si128(0x1b);
    auto x = _mm_clmulepi64_si128(_mm_cvtsi64_si128(a), _mm_cvtsi64_si128(b), 0);
    auto y = _mm_clmulepi64_si128(x, p, 1);
    auto z = _mm_clmulepi64_si128(y, p, 1);
    return _mm_cvtsi128_si64(_mm_xor_si128(x, _mm_xor_si128(y, z)));
}
#endif
} // namespace internal

// GF(2^64) 上の多項式の積。各係数の bit i が x^i を表し、x^64 = x^4 + x^3 + x + 1。
// 片方が空なら空配列。結果の長さ n = |a|+|b|-1 は 2^30 以下。
// 加法 FFT で時間 O(n log²(n+1))、追加空間 O(n)。
inline std::vector<std::uint64_t> convolution_gf_2_64(const std::vector<std::uint64_t>& a, const std::vector<std::uint64_t>& b) {
    if (a.empty() || b.empty()) return {};
    assert(a.size() + b.size() - 1 <= (1 << 30));
    using U = std::uint64_t;
    int n = int(a.size() + b.size() - 1);
    auto mul = internal::gf64_mul;
#if defined(__x86_64__) && defined(__GNUC__)
    if (__builtin_cpu_supports("pclmul")) mul = internal::gf64_mul_pclmul;
#endif
    if (std::min(a.size(), b.size()) <= 16) {
        std::vector<U> c(n);
        for (int i = 0; i < int(a.size()); ++i)
            for (int j = 0; j < int(b.size()); ++j) c[i + j] ^= mul(a[i], b[j]);
        return c;
    }

    // L(x) = x² + x とし、L(β[i+1]) = β[i], β[0] = 1 となる基底を作る。
    // 起点 x^63 の絶対トレースは 1 なので、L を 63 回適用すると 1 になる。
    std::array<U, 64> beta;
    beta[63] = U(1) << 63;
    for (int i = 63; i > 0; --i) beta[i - 1] = mul(beta[i], beta[i]) ^ beta[i];
    assert(beta[0] == 1);
    int size = int(std::bit_ceil(unsigned(n)));
    int height = std::countr_zero(unsigned(size));
    // 評価点 i はビット j ごとの β[j] の和。shift[i] では β[j] の代わりに β[j+1] を足す。
    std::vector<U> shift(size / 2);
    for (int i = 1; i < size / 2; ++i) shift[i] = shift[i & (i - 1)] ^ beta[1 + std::countr_zero(unsigned(i))];

    auto transform = [&](std::vector<U>& f, bool inverse) {
        for (int step = 0; step < height; ++step) {
            int h = inverse ? step : height - 1 - step;
            int s = 1 << h;
            for (int l = 0; l < size; l += 2 * s) {
                auto p = f.data() + l;
                // P = L の h 回合成。P(x) = Σ x^(2^j)（j は h の部分マスク）。
                // f = R + P Q と筆算で割り、下半分に R、上半分に Q を置く。逆は低次から戻す。
                // 最高次以外の項の次数は s/2 以下なので、商を s/2 項ずつまとめて処理できる。
                auto sweep = [&](int start) {
                    for (int j = h; j;) {
                        j = (j - 1) & h;
                        for (int i = start; i < start + s / 2; ++i) p[i + (1 << j)] ^= p[i + s];
                    }
                };
                if (!inverse) {
                    sweep(s / 2);
                    sweep(0);
                }
                // 評価点の上位ビットが共通なブロックでは P の値は左半分で t、右半分で t + 1。
                U t = shift[l / (2 * s)];
                for (int k = 0; k < s; ++k) {
                    if (inverse) p[k + s] ^= p[k];
                    p[k] ^= mul(p[k + s], t);
                    if (!inverse) p[k + s] ^= p[k];
                }
                if (inverse) {
                    sweep(0);
                    sweep(s / 2);
                }
            }
        }
    };

    std::vector<U> x(size), y(size);
    std::copy(a.begin(), a.end(), x.begin());
    std::copy(b.begin(), b.end(), y.begin());
    transform(x, false);
    transform(y, false);
    for (int i = 0; i < size; ++i) x[i] = mul(x[i], y[i]);
    transform(x, true);
    x.resize(n);
    return x;
}
