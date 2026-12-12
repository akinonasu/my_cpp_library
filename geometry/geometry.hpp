#pragma once
#include <algorithm>
#include <cassert>
#include <compare>
#include <cstdint>
#include <limits>

// 整数座標の点・ベクトル。比較は x, y の辞書順。加減算・定数倍の結果は long に収まること。
// 以下の幾何計算では差・積・和が符号付き 128 bit に収まること。各操作は時間・空間 O(1)。
struct Point {
    long x, y;

    constexpr Point(long x = 0, long y = 0) : x(x), y(y) {}

    constexpr Point operator+(Point p) const { return {x + p.x, y + p.y}; }
    constexpr Point operator-(Point p) const { return {x - p.x, y - p.y}; }
    constexpr Point operator*(long k) const { return {x * k, y * k}; }

    constexpr auto operator<=>(const Point&) const = default;
};

namespace internal {

inline constexpr long geometry_long(__int128_t x) {
    assert(std::numeric_limits<long>::min() <= x && x <= std::numeric_limits<long>::max());
    return long(x);
}

}  // namespace internal

// 内積・外積。dot, cross は戻り値が long に収まるときに使う。
inline constexpr __int128_t dot_wide(Point a, Point b) {
    return __int128_t(a.x) * b.x + __int128_t(a.y) * b.y;
}

inline constexpr __int128_t cross_wide(Point a, Point b) {
    return __int128_t(a.x) * b.y - __int128_t(a.y) * b.x;
}

inline constexpr long dot(Point a, Point b) { return internal::geometry_long(dot_wide(a, b)); }
inline constexpr long cross(Point a, Point b) { return internal::geometry_long(cross_wide(a, b)); }

// (b-a) と (c-a) の外積。差を取る前に型を広げる。
inline constexpr __int128_t cross_wide(Point a, Point b, Point c) {
    return (__int128_t(b.x) - a.x) * (__int128_t(c.y) - a.y)
         - (__int128_t(b.y) - a.y) * (__int128_t(c.x) - a.x);
}

inline constexpr __int128_t squared_distance(Point a, Point b) {
    __int128_t dx = __int128_t(a.x) - b.x, dy = __int128_t(a.y) - b.y;
    return dx * dx + dy * dy;
}

// 直線 ax + by + c = 0。a, b の少なくとも一方は非零。正規化後の係数は long に収まること。
// 構築・正規化は係数の最大絶対値 M に対し O(log(M+1))、判定・比較は O(1)。空間 O(1)。
struct Line {
    long a = 0, b = 0, c = 0;

    Line() = default;
    Line(long a, long b, long c) { assign(a, b, c); }

    Line(Point p, Point q) {
        assert(p != q);
        assign(__int128_t(q.y) - p.y, __int128_t(p.x) - q.x, cross_wide(q, p));
    }

    void normalize() { assign(a, b, c); }

    // eval は戻り値が long に収まるときに使う。
    __int128_t eval_wide(Point p) const { return __int128_t(a) * p.x + __int128_t(b) * p.y + c; }
    long eval(Point p) const { return internal::geometry_long(eval_wide(p)); }
    bool contains(Point p) const { return eval_wide(p) == 0; }
    bool is_parallel(const Line& l) const { return __int128_t(a) * l.b == __int128_t(b) * l.a; }
    bool is_orthogonal(const Line& l) const { return __int128_t(a) * l.a + __int128_t(b) * l.b == 0; }

    auto operator<=>(const Line&) const = default;

private:
    // 共通因子で割ってから long に戻し、先頭の非零係数を正にする。
    void assign(__int128_t x, __int128_t y, __int128_t z) {
        assert(x != 0 || y != 0);
        auto gcd = [](__int128_t u, __int128_t v) {
            while (v != 0) {
                __int128_t r = u % v;
                u = v;
                v = r;
            }
            return u < 0 ? -u : u;
        };
        __int128_t g = gcd(z, gcd(x, y));
        if (x < 0 || (x == 0 && y < 0)) g = -g;
        a = internal::geometry_long(x / g);
        b = internal::geometry_long(y / g);
        c = internal::geometry_long(z / g);
    }
};

// a → b に対する c の向き。左は 1、右は -1、同一直線上は 0。時間・空間 O(1)。
inline int orientation(Point a, Point b, Point c) {
    auto v = cross_wide(a, b, c);
    return (v > 0) - (v < 0);
}

// 端点を含む線分 ab 上に p があるか。a == b なら p == a のときだけ真。
inline bool on_segment(Point a, Point b, Point p) {
    return orientation(a, b, p) == 0 && std::min(a, b) <= p && p <= std::max(a, b);
}

inline constexpr int CCW_COUNTER_CLOCKWISE = 1;
inline constexpr int CCW_CLOCKWISE = -1;
inline constexpr int CCW_ONLINE_BACK = 2;
inline constexpr int CCW_ONLINE_FRONT = -2;
inline constexpr int CCW_ON_SEGMENT = 0;

// 同一直線上では a より後方、b より前方、線分上を区別する。
// a == b のとき、c == a なら線分上、それ以外なら前方とする。
inline int ccw(Point a, Point b, Point c) {
    int dir = orientation(a, b, c);
    if (dir) return dir;
    if (a == b) return c == a ? CCW_ON_SEGMENT : CCW_ONLINE_FRONT;
    if (b < a) {
        if (a < c) return CCW_ONLINE_BACK;
        if (c < b) return CCW_ONLINE_FRONT;
    } else {
        if (c < a) return CCW_ONLINE_BACK;
        if (b < c) return CCW_ONLINE_FRONT;
    }
    return CCW_ON_SEGMENT;
}

// 線分 ab と cd の交差判定。端点の接触・重なり・長さ 0 の線分も扱う。時間・空間 O(1)。
inline bool intersect(Point a, Point b, Point c, Point d) {
    if (a == b) return on_segment(c, d, a);
    if (c == d) return on_segment(a, b, c);
    return ccw(a, b, c) * ccw(a, b, d) <= 0 && ccw(c, d, a) * ccw(c, d, b) <= 0;
}
