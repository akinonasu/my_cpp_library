#pragma once
#include <cassert>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

// 拡張ユークリッドの互除法。a*x + b*y = gcd(a,b) を満たす係数と非負の gcd を返す。
// gcd が long に収まること。両方 0 なら {0, 1, 0}。時間 O(log(max(|a|,|b|)+2))、追加空間 O(1)。
struct ExtGCDResult {
    long gcd, x, y;
};

constexpr ExtGCDResult ext_gcd(long a, long b) {
    __int128_t s = a, t = b, x = 1, y = 0, u = 0, v = 1;
    while (t != 0) {
        __int128_t q = s / t;
        s -= q * t;
        x -= q * u;
        y -= q * v;
        std::swap(s, t);
        std::swap(x, u);
        std::swap(y, v);
    }
    if (s < 0) {
        s = -s;
        x = -x;
        y = -y;
    }
    assert(s <= std::numeric_limits<long>::max());
    return {long(s), long(x), long(y)};
}

// a*x ≡ b (mod m) の解を {最小非負解, 周期} で返す。解なしは {-1, 0}。
// m > 0。時間 O(log(m+1))、追加空間 O(1)。
constexpr std::pair<long, long> linear_congruence(long a, long b, long m) {
    assert(m > 0);
    auto [g, x, y] = ext_gcd(a, m);
    if (b % g != 0) return {-1, 0};
    long period = m / g;
    long r = long(__int128_t(x) * (b / g) % period);
    if (r < 0) r += period;
    return {r, period};
}

// 正の法 m における a の逆元。存在しなければ -1。時間 O(log(m+1))、追加空間 O(1)。
constexpr long mod_inv(long a, long m) {
    return linear_congruence(a, 1, m).first;
}

// 中国剰余定理。すべての x ≡ r[i] (mod m[i]) を満たす {最小非負解, 周期} を返す。
// 解なしは {-1, 0}、空なら {0, 1}。法は正で、最小公倍数が long に収まること。
// 法は互いに素でなくてもよい。法の最大値 M、式の数 n として時間 O(n log(M+1))、追加空間 O(1)。
inline std::pair<long, long> crt(const std::vector<long>& r, const std::vector<long>& m) {
    assert(r.size() == m.size());
    long x = 0, period = 1;
    for (int i = 0; i < int(m.size()); ++i) {
        assert(m[i] > 0);
        long target = r[i] % m[i];
        if (target < 0) target += m[i];
        // 現在の解 x + period*k に次の制約を課す。
        auto [k, step] = linear_congruence(period, target - x, m[i]);
        if (k == -1) return {-1, 0};
        assert(period <= std::numeric_limits<long>::max() / step);
        x += period * k;
        period *= step;
    }
    return {x, period};
}
