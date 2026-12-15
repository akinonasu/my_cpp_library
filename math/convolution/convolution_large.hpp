#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <vector>
#include "../modint_fast.hpp"
#if defined(__GNUC__) && defined(__x86_64__)
#include <immintrin.h>
#endif

namespace internal::large_convolution {
using Poly = std::vector<fps_mint>;

// ビット反転順に並ぶ評価点のうち、偶数番目を持つ。奇数番目の点は直前の点の符号反転。
inline Poly roots(int n) {
    Poly w(n / 2);
    w[0] = 1;
    for (int s = 1; s < n / 2; s *= 2) {
        auto z = fps_mint(3).pow((fps_mint::mod() - 1) / (4 * s));
        for (int i = 0; i < s; ++i) w[s + i] = w[i] * z;
    }
    return w;
}

template <bool inverse, int fixed = 0>
inline void scalar(Poly& a, const Poly& w, int l, int r, int half = fixed) {
    int s = fixed == 0 ? half : fixed;
    for (int first = l, j = l / (2 * s); first < r; first += 2 * s, ++j) {
        auto z = w[j];
        for (int i = first; i < first + s; ++i) {
            auto x = a[i], y = a[i + s];
            if constexpr (!inverse) y *= z;
            constexpr unsigned p = 2 * fps_mint::mod();
            a[i] = fps_mint::word(std::min(x.v + y.v, x.v + y.v - p));
            a[i + s] = fps_mint::word(std::min(x.v - y.v, x.v + p - y.v));
            if constexpr (inverse) a[i + s] *= z;
        }
    }
}

#if defined(__GNUC__) && defined(__x86_64__)
// 0 ≦ x < 2p の 8 個を固定の z 倍。h = ⌊2^32 z / p⌋ を使うと 0 ≦ xz - ⌊xh/2^32⌋p < 2p。
[[gnu::target("avx2")]] inline __m256i mul(__m256i x, __m256i z, __m256i h) {
    auto lo = _mm256_srli_epi64(_mm256_mul_epu32(x, h), 32);
    auto hi = _mm256_mul_epu32(_mm256_srli_epi64(x, 32), h);
    auto q = _mm256_blend_epi32(lo, hi, 0xaa);
    return _mm256_sub_epi32(_mm256_mullo_epi32(x, z), _mm256_mullo_epi32(q, _mm256_set1_epi32(fps_mint::mod())));
}

template <bool inverse>
[[gnu::target("avx2")]] void parallel(Poly& a, const Poly& w, int l, int r, int s) {
    auto p = _mm256_set1_epi32(2 * fps_mint::mod());
    for (int first = l, j = l / (2 * s); first < r; first += 2 * s, ++j) {
        unsigned c = w[j].val();
        auto z = _mm256_set1_epi32(c);
        auto h = _mm256_set1_epi32((static_cast<unsigned long>(c) << 32) / fps_mint::mod());
        for (int i = first; i < first + s; i += 8) {
            auto pa = reinterpret_cast<__m256i_u*>(a.data() + i);
            auto pb = reinterpret_cast<__m256i_u*>(a.data() + i + s);
            auto x = _mm256_loadu_si256(pa), y = _mm256_loadu_si256(pb);
            if constexpr (!inverse) y = mul(y, z, h);
            auto add = _mm256_add_epi32(x, y), sub = _mm256_sub_epi32(x, y);
            add = _mm256_min_epu32(add, _mm256_sub_epi32(add, p));
            sub = _mm256_min_epu32(sub, _mm256_add_epi32(sub, p));
            if constexpr (inverse) sub = mul(sub, z, h);
            _mm256_storeu_si256(pa, add);
            _mm256_storeu_si256(pb, sub);
        }
    }
}
#endif

template <bool inverse>
void transform(Poly& a, const Poly& w) {
    int n = int(a.size());
    // 細かい段をまとめて処理し、キャッシュ外への往復を減らす。
    constexpr int tile = 1 << 14;
    for (int phase = 0; phase < 2; ++phase) {
        bool local = inverse ? phase == 0 : phase == 1;
        int size = local ? std::min(tile, n) : n;
        int half = local ? 1 : tile;
        for (int l = 0; l < n; l += size) {
            for (int s = inverse ? half : size / 2; s >= half && s < size; s = inverse ? 2 * s : s / 2) {
                if (s == 1)
                    scalar<inverse, 1>(a, w, l, l + size);
                else if (s == 2)
                    scalar<inverse, 2>(a, w, l, l + size);
                else if (s == 4)
                    scalar<inverse, 4>(a, w, l, l + size);
#if defined(__GNUC__) && defined(__x86_64__)
                else if (__builtin_cpu_supports("avx2"))
                    parallel<inverse>(a, w, l, l + size, s);
#endif
                else
                    scalar<inverse>(a, w, l, l + size, s);
            }
        }
    }
    if constexpr (inverse) std::reverse(a.begin() + 1, a.end());
}

// A(t) = Σ t^i A_i(t^k) として k 本ずつに分ける。結果の各列の長さは ceil(len/k) 以下。
template <int k>
#if defined(__GNUC__) && !defined(__clang__) && defined(__x86_64__) && defined(__ELF__)
[[gnu::optimize("O3")]]
#endif
std::vector<int> multiply(const std::vector<int>& a, const std::vector<int>& b) {
    int len = int(a.size() + b.size() - 1);
    int n = std::max(2, int(std::bit_ceil(unsigned((len + k - 1) / k))));
    std::array<Poly, k> x, y;
    {
        auto w = roots(n);
        auto prepare = [&](auto& xx, const std::vector<int>& v) {
            for (auto& p : xx) p.resize(n);
            for (int i = 0; i < int(v.size()); ++i) xx[i % k][i / k] = fps_mint(v[i]);
            for (auto& p : xx) transform<false>(p, w);
        };
        prepare(x, a);
        prepare(y, b);
        // X = t^k。各評価点 X ごとに t の次数が k 以上の部分を X 倍して足す。
        constexpr unsigned mod = fps_mint::mod();
        for (int z = 0; z < n; ++z) {
            std::array<unsigned, k> u;
            std::array<unsigned, 2 * k - 1> v;
            auto t = (z & 1) ? -w[z / 2] : w[z / 2];
            for (int i = 0; i < k; ++i) {
                unsigned val = x[i][z].v;
                u[i] = std::min(val, val - mod);
                v[k - 1 + i] = y[i][z].v;
                if (i > 0) v[i - 1] = (t * y[i][z]).v;
            }
            // u < mod, v < 2mod。4 項分の積和にまとめて Montgomery 還元を 1 回だけ行う。
            for (int i = 0; i < k; ++i) {
                unsigned long sum = 0;
                for (int j = 0; j < k; ++j) sum += static_cast<unsigned long>(u[j]) * v[k - 1 + i - j];
                unsigned val = fps_mint::reduce(sum);
                x[i][z] = fps_mint::word(std::min(val, val - 2 * mod));
            }
        }
        for (auto& p : y) Poly{}.swap(p);
        for (auto& p : x) transform<true>(p, w);
    }
    auto scale = fps_mint(n).inv().val();
    std::vector<int> ans(len);
    // 逆変換の長さによる除算と Montgomery 表現の解除を一度に行う。
    for (int i = 0; i < len; ++i) {
        auto v = fps_mint::reduce(static_cast<unsigned long>(x[i % k][i / k].v) * scale);
        ans[i] = int(std::min(v, v - fps_mint::mod()));
    }
    return ans;
}
} // namespace internal::large_convolution

// 法 998244353 の畳み込み。各入力は 2^24 項以下、係数は任意の int。片方が空なら空配列。
// n=|a|+|b| として時間 O(n log(n+2))、追加空間 O(n)。最大時は入力込みで約 400 MiB。
inline std::vector<int> convolution_large(const std::vector<int>& a, const std::vector<int>& b) {
    if (a.empty() || b.empty()) return {};
    assert(std::max(a.size(), b.size()) <= (1 << 24));
    // 法の 2 冪の変換長は高々 2^23。出力がそれを超える場合だけ、添字の剰余類ごとに分ける。
    int len = int(a.size() + b.size() - 1);
    if (len <= (1 << 23)) return internal::large_convolution::multiply<1>(a, b);
    if (len <= (1 << 24)) return internal::large_convolution::multiply<2>(a, b);
    return internal::large_convolution::multiply<4>(a, b);
}
