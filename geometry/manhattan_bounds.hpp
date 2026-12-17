#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#ifdef LOCAL
#include <format>
#include <iostream>
#endif
#include <limits>

namespace monoid {

// 平面上の点群の x+y, x-y の範囲を合併する可換モノイド。既定値・e() は空、{x, y} は 1 点。
// farthest(x, y) は指定点からの最遠距離、diameter() は点群の直径。いずれも非空で答えが long に収まること。
// 座標は long、射影と差は 128 bit で計算する。各操作の時間・空間は O(1)。
struct ManhattanBounds {
    using S = ManhattanBounds;
    static constexpr bool commutative = true;

    ManhattanBounds() = default;
    ManhattanBounds(long x, long y) : min_u_(__int128_t(x) + y), max_u_(min_u_), min_v_(__int128_t(x) - y), max_v_(min_v_) {}

    static S e() { return {}; }
    static S op(const S& a, const S& b) {
        S res;
        res.min_u_ = std::min(a.min_u_, b.min_u_);
        res.max_u_ = std::max(a.max_u_, b.max_u_);
        res.min_v_ = std::min(a.min_v_, b.min_v_);
        res.max_v_ = std::max(a.max_v_, b.max_v_);
        return res;
    }

    bool operator==(const S&) const = default;
    bool empty() const { return min_u_ > max_u_; }

    long farthest(long x, long y) const {
        assert(!empty());
        __int128_t u = __int128_t(x) + y, v = __int128_t(x) - y;
        auto d = std::max({max_u_ - u, u - min_u_, max_v_ - v, v - min_v_});
        assert(d <= std::numeric_limits<long>::max());
        return long(d);
    }

    long diameter() const {
        assert(!empty());
        auto d = std::max(max_u_ - min_u_, max_v_ - min_v_);
        assert(d <= std::numeric_limits<long>::max());
        return long(d);
    }

    void dump() const {
#ifdef LOCAL
        if (empty()) std::cerr << "ManhattanBounds(empty)\n";
        else std::cerr << std::format("ManhattanBounds(u=[{}, {}], v=[{}, {}])\n", min_u_, max_u_, min_v_, max_v_);
#endif
    }

   private:
    static constexpr __int128_t inf = std::numeric_limits<__int128_t>::max();
    __int128_t min_u_ = inf, max_u_ = -inf;
    __int128_t min_v_ = inf, max_v_ = -inf;
};

} // namespace monoid
