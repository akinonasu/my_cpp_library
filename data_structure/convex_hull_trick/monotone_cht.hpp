#pragma once
#include <cassert>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <utility>

// 単調な Convex Hull Trick。傾き a は広義降順、問い合わせる整数 x は広義昇順。
// 追加と問い合わせを交互に行ってよい。a, b, x は long 全域。最小値は符号付き 128 bit。
// 構築 O(1)、add_line・query はそれぞれ償却 O(1)、追加した直線 n 本に対し空間 O(n+1)。
struct MonotoneCHT {
    // y = ax + b を追加。傾きが等しい直線は切片の小さいものだけ残す。
    void add_line(long a, long b) {
        assert(lines_.empty() || lines_.back().a >= a);
        if (!lines_.empty() && lines_.back().a == a) {
            if (lines_.back().b <= b) return;
            lines_.pop_back();
        }
        Line line{a, b};
        while (lines_.size() >= 2) {
            const auto& p = lines_[lines_.size() - 2];
            const auto& q = lines_.back();
            if (first(p, q) < first(q, line)) break;
            lines_.pop_back();
        }
        lines_.push_back(line);
    }

    // {直線が存在するか, 最小値}。空なら {false, 0}。
    std::pair<bool, __int128_t> query(long x) {
        assert(last_x_ <= x);
        last_x_ = x;
        if (lines_.empty()) return {false, 0};
        while (lines_.size() >= 2 && lines_[0].eval(x) >= lines_[1].eval(x))
            lines_.pop_front();
        return {true, lines_.front().eval(x)};
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (auto [a, b] : lines_) std::cerr << " (" << a << ", " << b << ')';
        std::cerr << " ]\n";
#endif
    }

   private:
    struct Line {
        long a, b;
        __int128_t eval(long x) const { return __int128_t(a) * x + b; }
    };
    std::deque<Line> lines_;
    long last_x_ = std::numeric_limits<long>::min();

    // p.a > q.a のとき q(x) <= p(x) となる最初の整数 x。
    // 交点の順序を外積で比較すると 128 bit でもあふれ得るので、切り上げ除算を使う。
    static __int128_t first(Line p, Line q) {
        __int128_t num = __int128_t(q.b) - p.b, den = __int128_t(p.a) - q.a;
        return num / den + (num % den > 0);
    }
};
