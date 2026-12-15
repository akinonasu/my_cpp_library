#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <utility>
#include <vector>
#include "../modint_fast.hpp"

namespace internal::recurrence_range {

using Poly = std::vector<fps_mint>;

// 各段の回転因子を使い回す。周波数をビット反転順で持つと、点 x と -x が隣り合う。
inline Poly roots(int n) {
    Poly w(n / 2);
    w[0] = 1;
    for (int s = 1; s < n / 2; s *= 2) {
        auto z = fps_mint(3).pow((fps_mint::mod() - 1) / (4 * s));
        for (int i = 0; i < s; ++i) w[s + i] = w[i] * z;
    }
    return w;
}

template <bool inverse = false>
void transform(Poly& a, const Poly& w) {
    int n = int(a.size());
    for (int s = inverse ? 1 : n / 2; s > 0 && s < n; s = inverse ? 2 * s : s / 2) {
        for (int l = 0, j = 0; l < n; l += 2 * s, ++j) {
            auto z = w[j];
            for (int i = l; i < l + s; ++i) {
                auto x = a[i], y = a[i + s];
                if constexpr (!inverse) y *= z;
                a[i] = x + y;
                a[i + s] = x - y;
                if constexpr (inverse) a[i + s] *= z;
            }
        }
    }
    if constexpr (inverse) {
        std::reverse(a.begin() + 1, a.end());
        auto scale = fps_mint(n).inv();
        for (auto& x : a) x *= scale;
    }
}

inline Poly multiply(Poly a, Poly b, const Poly& w) {
    int n = int(std::bit_ceil(unsigned(a.size() + b.size() - 1)));
    a.resize(n);
    b.resize(n);
    transform(a, w);
    transform(b, w);
    for (int i = 0; i < n; ++i) a[i] *= b[i];
    transform<true>(a, w);
    return a;
}

// Q(0)=1。1/Q の [k-d+1, k+m) の係数を返す。負の次数は 0 とする。
inline Poly reciprocal(Poly q, long k, int m, const Poly& w) {
    int d = int(q.size()) - 1;
    if (k == 0 && m == 1) {
        Poly a(d);
        a.back() = 1;
        return a;
    }

    // Q(x)Q(-x)=R(x²) とおくと 1/Q(x)=Q(-x)/R(x²)。
    // 必要な 1/R の係数は [⌊k/2⌋-d+1, ⌈(k+m)/2⌉)。k+m は直接計算しない。
    int bit = int(k & 1), half = (m + bit + 1) / 2;
    int n = int(std::bit_ceil(unsigned(std::max(d + 1, d + half - 1))));
    q.resize(2 * n);
    transform(q, w);
    Poly r(n);
    for (int i = 0; i < n; ++i) r[i] = q[2 * i] * q[2 * i + 1];
    transform<true>(r, w);
    r.resize(d + 1);
    auto a = reciprocal(std::move(r), k / 2, half, w);

    // a(x²) の評価値は 2 点ずつ同じ。積の 2n 次以上は d-2 次以下にしか折り返さない。
    a.resize(n);
    transform(a, w);
    for (int i = 0; i < n; ++i) {
        std::swap(q[2 * i], q[2 * i + 1]);
        q[2 * i] *= a[i];
        q[2 * i + 1] *= a[i];
    }
    transform<true>(q, w);
    auto first = q.begin() + (d - 1 + bit);
    return {first, first + (d + m - 1)};
}

} // namespace internal::recurrence_range

// 法 998244353、a[i] = c[0]*a[i-1] + ... + c[d-1]*a[i-d] の [k, k+m) の項を一括で返す。
// initial と c はともに d 項、k,m >= 0、2d+m <= 2^23。d=0 は零列、m=0 は空配列。
// 時間 O(d log(d+2) log(k+m+2) + m log(m+2))、追加空間 O(d log(k+m+2) + m)。
inline std::vector<int> linear_recurrence_range(const std::vector<int>& initial, const std::vector<int>& c, long k, int m) {
    namespace rr = internal::recurrence_range;
    assert(k >= 0 && m >= 0 && initial.size() == c.size() && 2 * c.size() + m <= (1 << 23));
    int d = int(c.size());
    if (!m || !d) return std::vector<int>(m);
    int n = int(std::bit_ceil(unsigned(2 * d + m)));
    auto w = rr::roots(n);
    rr::Poly p(initial.begin(), initial.end()), q(d + 1, 1);
    for (int i = 0; i < d; ++i) q[i + 1] = -fps_mint(c[i]);

    // 生成関数 P/Q の分子 P は、初期値と Q の積の先頭 d 項。
    p = rr::multiply(std::move(p), q, w);
    p.resize(d);
    auto window = rr::reciprocal(std::move(q), k, m, w);
    p = rr::multiply(std::move(p), std::move(window), w);
    std::vector<int> ans(m);
    for (int i = 0; i < m; ++i) ans[i] = int(p[d - 1 + i].val());
    return ans;
}
