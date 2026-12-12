#pragma once
#include <cassert>
#include <cstdint>
#include <limits>
#include <utility>

// i ∈ [0, n) について floor((a*i + b) / m) の総和を返す。n = 0 なら 0。
// n >= 0、m > 0、答えが long に収まること。a, b は負でもよい。
// 時間 O(log(m+1))、追加空間 O(1)。
inline long floor_sum(long n, long m, long a, long b) {
    assert(n >= 0 && m > 0);
    __int128_t ans = 0;
    while (true) {
        // 負の値も含め、a と b を [0, m) に正規化する。
        long qa = a / m, qb = b / m;
        a %= m;
        b %= m;
        if (a < 0) a += m, --qa;
        if (b < 0) b += m, --qb;
        ans += __int128_t(n) * (n - 1) / 2 * qa;
        ans += __int128_t(n) * qb;
        __int128_t y = __int128_t(a) * n + b;
        if (y < m) break;
        // 格子点をもう一方の軸から数え直す。
        n = long(y / m);
        b = long(y % m);
        std::swap(a, m);
    }
    assert(std::numeric_limits<long>::min() <= ans && ans <= std::numeric_limits<long>::max());
    return long(ans);
}
