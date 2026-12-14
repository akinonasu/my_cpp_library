#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <limits>
#include <set>
#include <utility>

// 区分線形な凸関数 f(x) を更新する。初期値は全点で 0。座標は整数。
// 各操作後の折れ点・取得する値（dump の最小値を含む）は long、内部の和・差は 128 bit に収まること。
// 折れ点 n 個（重複込み）で空間 O(n)。構築・定数加算・shift・min・argmin は O(1)。
// 片側・絶対値の加算は O(log(n+2))、get は O(n+1)。prefix_min・suffix_min は
// 消す折れ点 k 個に対して O(k+1)（各点は一度しか消えないので償却 O(1)）。
struct SlopeTrick {
    long min() const { return narrow(min_); }

    // 最小値を取る x の両端（両端を含む）。無限に続く側は long の下限・上限。
    std::pair<long, long> argmin() const {
        long l = left_.empty() ? std::numeric_limits<long>::min() : narrow(*left_.rbegin() + dl_);
        long r = right_.empty() ? std::numeric_limits<long>::max() : narrow(*right_.begin() + dr_);
        return {l, r};
    }

    void add_const(long c) { min_ += c; }

    // f(x) += max(a - x, 0)
    void add_a_minus_x(long a) {
        right_.insert(Wide(a) - dr_);
        auto it = right_.begin();
        Wide b = *it + dr_;
        right_.erase(it);
        min_ += a - b;
        left_.insert(b - dl_);
    }

    // f(x) += max(x - a, 0)
    void add_x_minus_a(long a) {
        left_.insert(Wide(a) - dl_);
        auto it = std::prev(left_.end());
        Wide b = *it + dl_;
        left_.erase(it);
        min_ += b - a;
        right_.insert(b - dr_);
    }

    void add_abs(long a) {
        add_a_minus_x(a);
        add_x_minus_a(a);
    }

    void prefix_min() { right_.clear(); }  // f(x) <- min_{y <= x} f(y)
    void suffix_min() { left_.clear(); }   // f(x) <- min_{y >= x} f(y)

    // f(x) <- min_{a <= x-y <= b} f(y)。移動量の下限 a と上限 b はともに含む。
    void shift(long a, long b) {
        assert(a <= b);
        dl_ += a;
        dr_ += b;
    }

    void shift(long d) { shift(d, d); }  // f(x) <- f(x - d)

    long get(long x) const {
        Wide y = min_;
        for (Wide a : left_) y += std::max<Wide>(0, a + dl_ - x);
        for (Wide a : right_) y += std::max<Wide>(0, x - (a + dr_));
        return narrow(y);
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "min=" << min() << " left=[";
        for (Wide a : left_) std::cerr << ' ' << narrow(a + dl_);
        std::cerr << " ] right=[";
        for (Wide a : right_) std::cerr << ' ' << narrow(a + dr_);
        std::cerr << " ]\n";
#endif
    }

private:
    // 左の各点 l が max(l - x, 0)、右の各点 r が max(x - r, 0) を担う。常に l <= r。
    using Wide = __int128_t;
    Wide min_ = 0, dl_ = 0, dr_ = 0;
    std::multiset<Wide> left_, right_;

    static long narrow(Wide x) {
        assert(std::numeric_limits<long>::min() <= x && x <= std::numeric_limits<long>::max());
        return long(x);
    }
};
