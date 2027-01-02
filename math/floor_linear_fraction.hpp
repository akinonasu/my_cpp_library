#pragma once
#include <cassert>
#include <cstdint>
#include <limits>
#include <utility>

// 整数 k ∈ [l, r) に対して floor((a*k+b)/(c*k+d)) が取る異なる整数の個数。空区間は 0。
// l <= r、区間内の全整数 k で c*k+d != 0、答えが long に収まること。係数・k は負でもよい。
// 分母の符号が変わる場合も可。時間 O(log(r-l+2))、追加空間 O(1)。
inline long count_distinct_floor_fraction(long a, long b, long c, long d, long l, long r) {
    using Wide = __int128_t;
    assert(l <= r);
    if (l == r) return 0;

    auto mag = [](Wide x) { return x < 0 ? -x : x; };
    auto floor_div = [](Wide p, Wide q) {
        if (q < 0) p = -p, q = -q;
        return p / q - (p % q < 0);
    };
    auto den = [&](Wide k) { return Wide(c) * k + d; };
    auto value = [&](Wide k) { return floor_div(Wide(a) * k + b, den(k)); };
    Wide det = mag(Wide(a) * d - Wide(b) * c);

    // 分母が同符号の区間では実数値が単調。分母の絶対値が小さい側から数える。
    auto count_branch = [&](Wide left, Wide right) {
        Wide first = left, last = right - 1;
        if (first == last) return Wide(1);
        if (mag(den(first)) > mag(den(last))) std::swap(first, last);
        Wide dir = first < last ? 1 : -1;
        Wide base = mag(den(first)), step = mag(Wide(c)), n = right - left;
        auto large_gap = [&](Wide i) {
            Wide q = base + step * i;
            // 隣接する実数値の差が1以上か。積 q*(q+step) は128bitを超え得る。
            return q <= det / (q + step);
        };

        // 差が1以上の接頭辺は全て別の床値。残りの辺は床値を飛ばさない。
        if (!large_gap(0)) return 1 + mag(value(last) - value(first));
        if (large_gap(n - 2)) return n;
        Wide lo = 0, hi = n - 1;
        while (hi - lo > 1) {
            Wide mid = lo + (hi - lo) / 2;
            if (large_gap(mid)) lo = mid;
            else hi = mid;
        }
        return hi + 1 + mag(value(last) - value(first + dir * hi));
    };

    Wide ql = den(l), qr = den(Wide(r) - 1);
    assert(ql != 0 && qr != 0);
    Wide ans;
    if ((ql < 0) == (qr < 0)) {
        ans = count_branch(l, r);
    } else {
        // 実数の極 -d/c が整数の間にある。整数の極が区間内にある入力は対象外。
        assert(Wide(d) % c != 0);
        Wide mid = floor_div(-Wide(d), c) + 1;
        ans = count_branch(l, mid) + count_branch(mid, r);
        // det が非零なら両枝は水平漸近線 a/c の両側にあり、共通の床値は高々1種類。
        // 漸近線に最も近い両外端の床値が等しいときだけ、その1種類を引く。
        // det = 0 のときは全点が同じ値のため、やはり1種類引く。
        if (value(l) == value(Wide(r) - 1)) --ans;
    }
    assert(ans <= std::numeric_limits<long>::max());
    return long(ans);
}
