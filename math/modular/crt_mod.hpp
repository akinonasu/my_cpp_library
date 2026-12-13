#pragma once
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <vector>
#include "../integer/ext_gcd.hpp"

// x ≡ r[i] (mod m[i]) の最小非負解と周期を、それぞれ mod で割った余りで返す。
// overflow は元の周期が long を超えるか。解なしは {-1, 0, false}、空なら {0, 1 % mod, false}。
// m[i], mod は正で、互いに素でなくてもよい。r と m は同じ長さ n で int に収まること。
// 法の最大値 M として時間 O(n² log(M+1))、追加空間 O(n)。周期が long に収まるなら crt の方が速い。
struct CrtModResult {
    long residue, period;
    bool overflow;
};

inline CrtModResult crt_mod(const std::vector<long>& r, const std::vector<long>& m, long mod) {
    assert(r.size() == m.size() && mod > 0);
    int n = int(m.size());
    std::vector<long> base(n), digit(n);
    long residue = 0, period = 1 % mod, exact = 1;
    bool overflow = false;
    for (int i = 0; i < n; ++i) {
        assert(m[i] > 0);
        // これまでの解を x + P*k とする。P は基数の積。混合基数表示から x mod m[i] を求める。
        long x = 0;
        for (int j = i - 1; j >= 0; --j) x = long((__int128_t(x) * base[j] + digit[j]) % m[i]);

        // g = gcd(P, m[i]) で割った合同式を解く。P を作らず、基数ごとに共通因子を取り除く。
        long step = m[i], coeff = 1;
        for (int j = 0; j < i; ++j) {
            long d = std::gcd(step, base[j]);
            step /= d;
            coeff = long(__int128_t(coeff) * (base[j] / d) % step);
        }
        long g = m[i] / step;
        __int128_t diff = __int128_t(r[i]) - x;
        if (diff % g != 0) return {-1, 0, false};
        base[i] = step;
        digit[i] = long(diff / g % step * mod_inv(coeff, step) % step);
        if (digit[i] < 0) digit[i] += step;

        residue = long((residue + __int128_t(period) * digit[i]) % mod);
        period = long(__int128_t(period) * step % mod);
        if (!overflow) {
            if (exact > std::numeric_limits<long>::max() / step)
                overflow = true;
            else
                exact *= step;
        }
    }
    return {residue, period, overflow};
}
