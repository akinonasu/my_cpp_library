#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <utility>
#include "ext_gcd.hpp"

// ax + by = c を満たす整数点 (x, y) ∈ [xl, xr) × [yl, yr) の個数。空なら 0。
// 係数・端点は long 全域。全点が解でも個数は符号なし 128 bit に収まる。
// 時間 O(log(max(|a|, |b|)+2))、追加空間 O(1)。
inline __uint128_t count_diophantine(long a, long b, long c, long xl, long xr, long yl, long yr) {
    assert(xl <= xr && yl <= yr);
    if (xl == xr || yl == yr) return 0;
    using Wide = __int128_t;
    Wide w = Wide(xr) - xl, h = Wide(yr) - yl;
    if (!a && !b) return c == 0 ? __uint128_t(w) * h : 0;
    if (!a) {
        Wide y = Wide(c) / b;
        return y * b == c && yl <= y && y < yr ? w : 0;
    }
    if (!b) {
        Wide x = Wide(c) / a;
        return x * a == c && xl <= x && x < xr ? h : 0;
    }

    // 両方が long の最小値のときだけ gcd が long に収まらない。
    if (a == b && a == std::numeric_limits<long>::min()) {
        if (c != 0 && c != a) return 0;
        c = c == a;
        a = b = 1;
    }
    auto [g, x, y] = ext_gcd(a, b);
    if (c % g) return 0;
    // l <= u + d*t < r を t の半開区間に直す。
    auto interval = [](Wide u, Wide d, long l, long r) {
        auto ceil_div = [](Wide v, Wide m) { return v / m + (v % m > 0); };
        if (d > 0) return std::pair{ceil_div(l - u, d), ceil_div(r - u, d)};
        return std::pair{ceil_div(u - r + 1, -d), ceil_div(u - l + 1, -d)};
    };
    auto [l, r] = interval(Wide(x) * (c / g), b / g, xl, xr);
    auto [s, t] = interval(Wide(y) * (c / g), -Wide(a) / g, yl, yr);
    return std::max<Wide>(0, std::min(r, t) - std::max(l, s));
}
