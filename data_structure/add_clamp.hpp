#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>

namespace monoid {

// 加算・下限制約 chmax・上限制約 chmin を左から順に適用する非可換モノイド。
// {} と e() は恒等写像。f.then(g) と op(f, g) はともに x を g(f(x)) に写す。
// 基本操作は合成後の列全体で 2^60 個以下、引数と最終結果は long に収まること。
// 途中の値は long を超えてよい。構築・合成・評価はいずれも時間・空間 O(1)。
struct AddClamp {
    using S = AddClamp;
    static constexpr bool commutative = false;

    AddClamp() = default;
    static S e() { return {}; }
    static S add(long d) { return {d, -inf, inf}; }
    static S chmax(long lo) { return {0, lo, inf}; }
    static S chmin(long hi) { return {0, -inf, hi}; }

    // g は単調なので、両端の行き先が合成後の上下限になる。無限端には加算しない。
    S then(const S& g) const {
        return {shift_ + g.shift_, lo_ == -inf ? g.lo_ : g.apply(lo_), hi_ == inf ? g.hi_ : g.apply(hi_)};
    }
    static S op(const S& f, const S& g) { return f.then(g); }

    long operator()(long x) const {
        auto y = apply(x);
        assert(std::numeric_limits<long>::min() <= y && y <= std::numeric_limits<long>::max());
        return long(y);
    }

    void dump() const {
#ifdef LOCAL
        auto print = [](auto& self, __int128_t x) -> void {
            if (x == -inf || x == inf) {
                std::cerr << (x < 0 ? "-inf" : "inf");
                return;
            }
            if (x < 0) {
                std::cerr << '-';
                x = -x;
            }
            if (x >= 10) self(self, x / 10);
            std::cerr << int(x % 10);
        };
        std::cerr << "AddClamp(shift=";
        print(print, shift_);
        std::cerr << ", lo=";
        print(print, lo_);
        std::cerr << ", hi=";
        print(print, hi_);
        std::cerr << ")\n";
#endif
    }

   private:
    static constexpr __int128_t inf = __int128_t(1) << 125;
    __int128_t shift_ = 0, lo_ = -inf, hi_ = inf;

    AddClamp(__int128_t shift, __int128_t lo, __int128_t hi) : shift_(shift), lo_(lo), hi_(hi) {}
    __int128_t apply(__int128_t x) const { return std::clamp(x + shift_, lo_, hi_); }
};

} // namespace monoid
