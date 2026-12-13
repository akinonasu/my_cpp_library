#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <utility>
#include <vector>
#include "../convolution/convolution.hpp"
#include "../modular/modint_fast.hpp"
#include "linear_recurrence.hpp"

namespace internal::bostan_mori {

inline constexpr int mod = 998244353;

inline int normalize(int x) {
    x %= mod;
    return x < 0 ? x + mod : x;
}

inline int mul(int a, int b) { return int(long(a) * b % mod); }

inline int power(int a, int e) {
    int b = 1;
    for (; e; e >>= 1, a = mul(a, a))
        if (e & 1) b = mul(a, b);
    return b;
}

} // namespace internal::bostan_mori

// 法 998244353 で [x^n] P(x)/Q(x) を求める。昇べき順、整数係数は負でもよい。
// n >= 0、Q(0) != 0 (mod 998244353)。P が空なら 0。P の次数は Q 以上でもよい。
// d = max(|P|, |Q|) <= 2^22。時間 O(d log(d+2) log(n+2))、追加空間 O(d)。
inline int bostan_mori(std::vector<int> p, std::vector<int> q, long n) {
    namespace bm = internal::bostan_mori;
    constexpr int mod = bm::mod, inv2 = (mod + 1) / 2;
    assert(n >= 0 && !q.empty() && bm::normalize(q[0]) != 0);
    assert(std::max(p.size(), q.size()) <= (1 << 22));
    if (p.empty()) return 0;
    if (!n) return bm::mul(bm::normalize(p[0]), bm::power(bm::normalize(q[0]), mod - 2));
    int d = int(std::max(p.size(), q.size()));
    for (int& x : p) x = bm::normalize(x);
    for (int& x : q) x = bm::normalize(x);
    p.resize(d);
    q.resize(d);
    if (d <= 32) {
        for (; n; n >>= 1) {
            auto neg = q;
            for (int i = 1; i < d; i += 2)
                if (neg[i]) neg[i] = mod - neg[i];
            auto u = convolution(p, neg), v = convolution(q, neg);
            u.push_back(0);
            for (int i = 0; i < d; ++i) {
                p[i] = u[2 * i + (n & 1)];
                q[i] = v[2 * i];
            }
        }
    } else {
        int m = int(std::bit_ceil(unsigned(d)));
        int step = bm::power(3, mod - 1 - (mod - 1) / (2 * m));
        std::vector<int> odd_scale(m, inv2);
        for (int i = 1; i < m; ++i) odd_scale[i] = bm::mul(odd_scale[i - 1], step);
        for (; n; n >>= 1) {
            p.resize(2 * m);
            q.resize(2 * m);
            ntt(p);
            ntt(q);
            // 点 w^i と -w^i で P(x)Q(-x) を評価し、必要な偶数次または奇数次だけ取り出す。
            // Q(x)Q(-x) は偶数次のみなので、逆変換はどちらも半分の長さで済む。
            for (int i = 0; i < m; ++i) {
                int a = bm::mul(p[i], q[i + m]), b = bm::mul(p[i + m], q[i]);
                p[i] = n & 1 ? bm::mul(bm::normalize(a - b), odd_scale[i]) : bm::mul(bm::normalize(a + b), inv2);
                q[i] = bm::mul(q[i], q[i + m]);
            }
            p.resize(m);
            q.resize(m);
            ntt(p, true);
            ntt(q, true);
            p.resize(d);
            q.resize(d);
        }
    }
    return bm::mul(p[0], bm::power(q[0], mod - 2));
}

// a[i] = c[0]*a[i-1] + ... + c[d-1]*a[i-d] の a[n]、添字は 0 始まり。
// initial と c はともに d 項（d <= 2^22-1）、n >= 0。両方が空なら 0。
// 法 998244353、時間 O((d+1) log(d+2) log(n+2))、追加空間 O(d+1)。
inline int linear_recurrence_nth(const std::vector<int>& initial, const std::vector<int>& c, long n) {
    assert(n >= 0 && initial.size() == c.size() && c.size() < (1 << 22));
    if (initial.empty()) return 0;
    if (n < long(initial.size())) return internal::bostan_mori::normalize(initial[n]);

    std::vector<int> q(c.size() + 1, 1);
    for (int i = 0; i < int(c.size()); ++i) q[i + 1] = -internal::bostan_mori::normalize(c[i]);
    auto p = convolution(initial, q);
    p.resize(c.size());
    return bostan_mori(std::move(p), std::move(q), n);
}

// 先頭列から最短の線形漸化式を推定し a[n] を返す。添字は 0 始まり、法 998244353。
// n >= 0、先頭列の長さ m < 2^22。既知の範囲は直接返し、零列（空も含む）は 0。
// 真の次数が高々 d と分かっていれば先頭 2d 項で復元できる。短いと外挿は一意とは限らない。
// 推定 O(m²)、第 n 項 O((d+1) log(d+2) log(n+2))、追加空間 O(m+1)。
inline int infer_linear_recurrence_nth(const std::vector<int>& prefix, long n) {
    assert(n >= 0 && prefix.size() < (1 << 22));
    if (n < long(prefix.size())) return internal::bostan_mori::normalize(prefix[n]);
    std::vector<fps_mint> a(prefix.begin(), prefix.end());
    auto coef = berlekamp_massey(a);
    std::vector<int> c;
    c.reserve(coef.size());
    for (auto x : coef) c.push_back(int(x.val()));
    return linear_recurrence_nth({prefix.begin(), prefix.begin() + c.size()}, c, n);
}
