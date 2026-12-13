#pragma once
#include <cassert>
#include <cstdint>
#include <utility>

// i ∈ [0, n) で (a*i + b) mod m が x 未満になる個数。剰余は [0, m) に取る。
// n >= 0、m > 0。a, b, x は負でもよい。時間 O(log(m+1))、追加空間 O(1)。
inline long count_mod_less(long n, long m, long a, long b, long x) {
    assert(n >= 0 && m > 0);
    if (n == 0 || x <= 0) return 0;
    if (x >= m) return n;
    a %= m;
    b %= m;
    if (a < 0) a += m;
    if (b < 0) b += m;

    // 0 <= a < m, -m < b < m。差を取る前の床関数和は long を超え得る。
    auto sum = [](long n, long m, long a, long b) {
        __int128_t ans = 0;
        if (b < 0) b += m, ans -= n;
        while (true) {
            ans += __int128_t(n) * (n - 1) / 2 * (a / m) + __int128_t(n) * (b / m);
            a %= m;
            b %= m;
            __int128_t y = __int128_t(a) * n + b;
            if (y < m) return ans;
            n = long(y / m);
            b = long(y % m);
            std::swap(a, m);
        }
    };
    // floor(t/m) - floor((t-x)/m) は t mod m < x のときだけ 1。
    return long(sum(n, m, a, b) - sum(n, m, a, b - x));
}
