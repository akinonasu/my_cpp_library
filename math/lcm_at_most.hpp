#pragma once

#include <cassert>
#include <numeric>

// 非負整数 a, b の最小公倍数が limit 以下ならその値、超えるなら -1 を返す。
// 0 <= a, b, limit <= LONG_MAX。a または b が 0 なら 0。
// 掛け算の前に上限を調べるのでオーバーフローしない。時間 O(log(min(a, b)+2))、追加空間 O(1)。
inline long lcm_at_most(long a, long b, long limit) {
    assert(0 <= a && 0 <= b && 0 <= limit);
    if (a == 0 || b == 0) return 0;
    a /= std::gcd(a, b);
    if (a > limit / b) return -1;
    return a * b;
}
