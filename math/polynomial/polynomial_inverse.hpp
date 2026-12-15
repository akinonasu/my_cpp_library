#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <utility>
#include <vector>
#include "../convolution/convolution.hpp"
#include "formal_power_series.hpp"
#include "polynomial_division.hpp"

namespace internal::poly_inverse {

using Poly = std::vector<int>;

inline void trim(Poly& a) {
    while (!a.empty() && !a.back()) a.pop_back();
}

inline Poly dot(const Poly& a, const Poly& b, const Poly& x, const Poly& y) {
    auto u = convolution(a, x), v = convolution(b, y);
    u.resize(std::max(u.size(), v.size()));
    for (int i = 0; i < int(v.size()); ++i) u[i] = fps::normalize(u[i] + v[i]);
    trim(u);
    return u;
}

// 商 q による互除法の 1 手を係数の列にも反映する。
inline void step(Poly& x, Poly& y, const Poly& q) {
    auto z = convolution(q, y);
    x.resize(std::max(x.size(), z.size()));
    for (int i = 0; i < int(z.size()); ++i) x[i] = fps::normalize(x[i] - z[i]);
    trim(x);
    x.swap(y);
}

struct Transform {
    Poly a{1}, b, c, d{1};

    void apply(Poly& x, Poly& y, bool reduce = false) const {
        if (c.empty()) return;
        int m = int(std::max({a.size(), b.size(), c.size(), d.size()}));
        int n = int(std::max(x.size(), y.size()));
        if (std::min(m, n) <= 32) {
            auto u = dot(a, b, x, y);
            y = dot(c, d, x, y);
            x = std::move(u);
            return;
        }
        // 互除法で次数が下がる列には長さ n 以上の巡回積で十分。両行で x, y の変換を共有する。
        int len = int(std::bit_ceil(unsigned(reduce ? n : m + n - 1)));
        auto transform = [len](Poly& v) {
            v.resize(len);
            ntt(v);
        };
        transform(x);
        transform(y);
        auto row = [&](Poly p, Poly q) {
            transform(p);
            transform(q);
            for (int i = 0; i < len; ++i) p[i] = int((long(p[i]) * x[i] + long(q[i]) * y[i]) % fps::mod);
            ntt(p, true);
            trim(p);
            return p;
        };
        auto u = row(a, b);
        y = row(c, d);
        x = std::move(u);
    }
};

// deg(f) > deg(g)。互除法で初めて deg(g) < m になるまでの変換行列を返す。
inline Transform half_gcd(Poly f, Poly g) {
    int m = int(f.size()) / 2;
    Transform t;
    if (int(g.size()) <= m) return t;
    if (m > 64) {
        // 前半の商は上位係数だけで決まる。
        t = half_gcd({f.begin() + m, f.end()}, {g.begin() + m, g.end()});
        t.apply(f, g, true);
    }
    while (int(g.size()) > m) {
        auto [q, r] = polynomial_divmod(f, g);
        f = std::move(g);
        g = std::move(r);
        step(t.a, t.c, q);
        step(t.b, t.d, q);
        if (m > 64 && int(g.size()) > m) {
            // 上位部分の次数を 2(deg(f) - m) にすると、後半の停止位置がちょうど m になる。
            int l = 2 * m - (int(f.size()) - 1);
            auto s = half_gcd({f.begin() + l, f.end()}, {g.begin() + l, g.end()});
            s.apply(t.a, t.c);
            s.apply(t.b, t.d);
            break;
        }
    }
    return t;
}

// uf + vg = 1 となる係数を、次数の小さい末尾から合成する。互いに素でない場合は両方空。
inline std::pair<Poly, Poly> bezout(Poly f, Poly g) {
    if (g.empty()) return {};
    if (g.size() == 1) return {{}, {fps::power(g[0], fps::mod - 2)}};
    auto t = half_gcd(f, g);
    t.apply(f, g, true);
    if (g.size() > 1) {
        auto [q, r] = polynomial_divmod(f, g);
        f = std::move(g);
        g = std::move(r);
        step(t.a, t.c, q);
        step(t.b, t.d, q);
    }
    auto [u, v] = bezout(std::move(f), std::move(g));
    if (u.empty() && v.empty()) return {};
    std::swap(t.b, t.c);
    t.apply(u, v);
    return {std::move(u), std::move(v)};
}

} // namespace internal::poly_inverse

// 法 998244353 で f h ≡ 1 (mod g), deg(h) < deg(g) となる {true, h} を返す。なければ {false, {}}。
// g は非零。昇べき順、出力係数は [0, 998244353)。末尾の 0 は除き、g が定数なら {true, {}}。
// n = max(|f|, |g|) <= 2^22。時間 O(n log^2(n+2))、追加空間 O(n)。
inline std::pair<bool, std::vector<int>> polynomial_inverse(const std::vector<int>& f, const std::vector<int>& g) {
    namespace pi = internal::poly_inverse;
    namespace fps = internal::fps;
    assert(std::max(f.size(), g.size()) <= (1 << 22));
    auto a = fps::prefix(g, 0, int(g.size()));
    pi::trim(a);
    assert(!a.empty());
    if (a.size() == 1) return {true, {}};
    auto b = polynomial_divmod(f, a).second;
    auto [u, v] = pi::bezout(std::move(a), std::move(b));
    return {!v.empty(), std::move(v)};
}
