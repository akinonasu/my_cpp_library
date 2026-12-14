#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <utility>

// Stern–Brocot 木。分数は {分子, 分母}、1/0 は正の無限大を表す。
// 根は 1/1。左右に k 段まとめて移動できる。取得する各成分は long に収まること。
// 初期化・移動・取得はすべて時間・空間 O(1)。
struct SternBrocotTree {
    using Fraction = std::pair<long, long>;

    Fraction lower() const { return lo_; }
    Fraction upper() const { return hi_; }
    Fraction value() const { return advance(lo_, hi_, 1); }

    void go_left(long k = 1) { hi_ = advance(hi_, lo_, k); }
    void go_right(long k = 1) { lo_ = advance(lo_, hi_, k); }

    void dump() const {
#ifdef LOCAL
        std::cerr << lo_.first << '/' << lo_.second << " < "
                  << value().first << '/' << value().second << " < "
                  << hi_.first << '/' << hi_.second << '\n';
#endif
    }

private:
    Fraction lo_{0, 1}, hi_{1, 0};

    static Fraction advance(Fraction a, Fraction b, long k) {
        assert(k >= 0);
        assert(__int128_t(a.first) + __int128_t(k) * b.first <= std::numeric_limits<long>::max());
        assert(__int128_t(a.second) + __int128_t(k) * b.second <= std::numeric_limits<long>::max());
        return {a.first + k * b.first, a.second + k * b.second};
    }
};

// 非負の目標値を下から・上から挟む最良の既約分数を返す。完全一致なら両方が同じ値。
// 0 <= 分子 <= max_num、1 <= 分母 <= max_den。上側が存在しなければ 1/0。
// compare(p,q) は p/q が目標より小・等・大のとき、それぞれ負・0・正を返す。
// 同じ向きの移動を倍々探索と二分探索でまとめる。比較 O(log(max_num+max_den+2)) 回、空間 O(1)。
template <class F>
std::pair<SternBrocotTree::Fraction, SternBrocotTree::Fraction>
stern_brocot_search(long max_den, F compare, long max_num = std::numeric_limits<long>::max()) {
    assert(max_den >= 1 && max_num >= 0);
    SternBrocotTree tree;
    if (compare(0, 1) == 0) return {tree.lower(), tree.lower()};
    while (true) {
        auto [a, b] = tree.lower();
        auto [c, d] = tree.upper();
        if (a > max_num - c || b > max_den - d) return {tree.lower(), tree.upper()};
        auto dir = compare(a + c, b + d);
        if (dir == 0) return {tree.value(), tree.value()};
        // 動かす側を a/b にそろえ、(a + k*c)/(b + k*d) が目標を越えない最大の k を探す。
        if (dir > 0) {
            std::swap(a, c);
            std::swap(b, d);
        }
        long limit = c ? (max_num - a) / c : max_den;
        if (d) limit = std::min(limit, (max_den - b) / d);
        auto fits = [&](long k) {
            auto s = compare(a + k * c, b + k * d);
            return dir < 0 ? s <= 0 : s >= 0;
        };
        long k = 1;
        while (k < limit) {
            long r = k + std::min(k, limit - k);
            if (fits(r)) {
                k = r;
                continue;
            }
            while (r - k > 1) {
                long m = k + (r - k) / 2;
                if (fits(m)) k = m;
                else r = m;
            }
            break;
        }
        if (dir < 0) tree.go_right(k);
        else tree.go_left(k);
        if (k > 1 && compare(a + k * c, b + k * d) == 0) {
            auto x = dir < 0 ? tree.lower() : tree.upper();
            return {x, x};
        }
    }
}

namespace internal {

struct SqrtCandidates {
    using Fraction = std::pair<__int128_t, long>;
    Fraction lower, upper;
    bool prefer_lower;
};

// √n の連分数で Stern–Brocot 木を同じ方向に進む回数を直接求める。
// 分子は最大でも (floor(√n)+1)*max_den なので 128 bit に収まる。
inline SqrtCandidates sqrt_candidates(long n, long max_den) {
    assert(n >= 0 && max_den >= 1);
    long root = 0, hi = std::min(n, 1L << 32) + 1;
    while (hi - root > 1) {
        long mid = (root + hi) / 2;
        if (__int128_t(mid) * mid <= n) root = mid;
        else hi = mid;
    }
    if (root * root == n) return {{root, 1}, {root, 1}, true};

    SqrtCandidates::Fraction a{0, 1}, b{1, 0};
    bool lower_a = true;
    long m = 0, d = 1;
    while (true) {
        // 残りの連分数は (√n + m)/d。分母上限に当たるときだけ歩数を切り詰める。
        long k = (root + m) / d;
        if (b.second) k = std::min(k, (max_den - a.second) / b.second);
        a.first += k * b.first;
        a.second += k * b.second;
        m = k * d - m;
        if (a.second > max_den - b.second) {
            // 下限 p/q と上限 r/s は qr-ps = 1。中点が √n より大きい条件は
            // (ps+qr)^2 - 4n(qs)^2 = 4qs(pr-nqs)+1 > 0、つまり pr-nqs >= 0。
            // 更新後の pr-nqs は a が下限なら m、上限なら -m。大きな積は不要。
            if (lower_a) return {a, b, m >= 0};
            return {b, a, m <= 0};
        }
        d = (n - m * m) / d;
        std::swap(a, b);
        lower_a = !lower_a;
    }
}

template <class T>
std::pair<T, long> sqrt_fraction(SqrtCandidates::Fraction x) {
    assert(x.first <= std::numeric_limits<T>::max());
    return {T(x.first), x.second};
}

// 非負の n/d を連分数で近似する。p0/q0 と p1/q1 は木の隣り合う境界。
// 有理数では同方向の移動回数が商から直接分かる。
inline SternBrocotTree::Fraction limit_fraction(__uint128_t n, __uint128_t d, bool negative, long max_den) {
    assert(d > 0 && max_den >= 1);
    using Wide = __uint128_t;
    Wide p0 = 0, q0 = 1, p1 = 1, q1 = 0;
    bool lower0 = !negative;
    while (d != 0) {
        Wide k = n / d;
        if (q1) k = std::min(k, (Wide(max_den) - q0) / q1);
        p0 += k * p1;
        q0 += k * q1;
        n -= k * d;
        if (q0 + q1 > Wide(max_den)) {
            // 両候補の絶対誤差は n/q0 と d/q1 に比例する。
            // n*q1 + d*q0 は元の分母なので、各積も同じ型に収まる。
            Wide e0 = n * q1, e1 = d * q0;
            if (e0 < e1 || (e0 == e1 && (q0 < q1 || (q0 == q1 && lower0)))) {
                p1 = p0;
                q1 = q0;
            }
            break;
        }
        std::swap(n, d);
        std::swap(p0, p1);
        std::swap(q0, q1);
        lower0 = !lower0;
    }
    assert(p1 <= Wide(std::numeric_limits<long>::max()) + negative);
    return {long(negative ? -__int128_t(p1) : __int128_t(p1)), long(q1)};
}

}  // namespace internal

// 分母が max_den 以下で √n に最も近い既約分数 {分子, 分母}。完全平方数なら {√n, 1}。
// n >= 0、max_den >= 1。分子が long を超え得るなら T に __int128_t を指定する。
// 時間 O(log(n+2) + log(max_den+1))、追加空間 O(1)。浮動小数点は使わない。
template <class T = long>
std::pair<T, long> sqrt_approximation(long n, long max_den = 1'000'000) {
    auto [lo, hi, prefer_lower] = internal::sqrt_candidates(n, max_den);
    return internal::sqrt_fraction<T>(prefer_lower ? lo : hi);
}

// 同じ条件・計算量で √n 以下の最大値と √n 以上の最小値を返す。両方の分子が T に収まること。
template <class T = long>
std::pair<std::pair<T, long>, std::pair<T, long>> sqrt_bounds(long n, long max_den = 1'000'000) {
    auto bounds = internal::sqrt_candidates(n, max_den);
    return {internal::sqrt_fraction<T>(bounds.lower), internal::sqrt_fraction<T>(bounds.upper)};
}

// 分母が max_den 以下で num/den に最も近い既約分数。負数も可。返す分母は正。
// 同じ誤差なら分母が小さい方、さらに同じなら値が小さい方を選ぶ。
// den != 0、max_den >= 1、答えの分子は long に収まること。時間 O(log(max_den+1))、空間 O(1)。
inline SternBrocotTree::Fraction limit_denominator(long num, long den, long max_den) {
    assert(den != 0);
    auto magnitude = [](long x) { return x < 0 ? -__int128_t(x) : __int128_t(x); };
    return internal::limit_fraction(magnitude(num), magnitude(den), (num < 0) != (den < 0), max_den);
}

inline SternBrocotTree::Fraction limit_denominator(SternBrocotTree::Fraction x, long max_den = 1'000'000) {
    return limit_denominator(x.first, x.second, max_den);
}

// long double が実際に保持する二進数を近似する。丸め前の √n を近似するときは sqrt_approximation を使う。
// x は有限で long の範囲内。上限・同点規則・計算量は有理数版と同じ。
inline SternBrocotTree::Fraction limit_denominator(long double x, long max_den = 1'000'000) {
    assert(max_den >= 1 && std::isfinite(x));
    assert(std::numeric_limits<long>::min() <= x && x <= std::numeric_limits<long>::max());
    // 2^-64 未満では、分母が long の正の最小分数の半分にも届かない。
    if (std::abs(x) < 0x1p-64L) return {0, 1};
    int exp;
    long double f = std::frexp(std::abs(x), &exp);
    static_assert(std::numeric_limits<long double>::digits <= 64);
    auto num = __uint128_t(std::ldexp(f, 64));
    return internal::limit_fraction(num, __uint128_t(1) << (64 - exp), x < 0, max_den);
}
