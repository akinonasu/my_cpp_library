#pragma once
#include <cassert>
#include <iostream>
#include <iterator>
#include <map>
#include <utility>

// [lo, hi) を値の等しい極大区間に分けて管理する。lo <= hi、T はコピーと == が可能な型。
// 区間数を m、[l, r) と交わる区間数を k とする。値の操作と通知が O(1) のとき、
// 構築・interval_count は O(1)、get は O(log(m+1))、assign・for_each は O(log(m+1)+k)。
// 空間 O(m+1)。1 回の代入で増える境界は高々 2 個なので、q 回の代入の総時間は O(q log(q+1))。
// lo <= l <= r <= hi とし、空区間は何もしない。通知中にこの構造を変更しないこと。
template <class T>
struct IntervalMap {
    IntervalMap(long lo, long hi, const T& initial) : lo_(lo), hi_(hi) {
        assert(lo <= hi);
        if (lo < hi) runs_.emplace(lo, initial);
    }

    int interval_count() const { return int(runs_.size()); }

    T get(long x) const {
        assert(lo_ <= x && x < hi_);
        return std::prev(runs_.upper_bound(x))->second;
    }

    // 各区間を [l, r) に切り詰め、左から順に report(左端, 右端, 値) を呼ぶ。
    template <class F>
    void for_each(long l, long r, F report) const {
        assert(lo_ <= l && l <= r && r <= hi_);
        if (l == r) return;
        for (auto it = std::prev(runs_.upper_bound(l)); l < r; ++it) {
            auto next = std::next(it);
            long end = next == runs_.end() || r < next->first ? r : next->first;
            report(l, end, it->second);
            l = end;
        }
    }

    void assign(long l, long r, T value) {
        assert(lo_ <= l && l <= r && r <= hi_);
        if (l == r) return;

        // r より右に残す値を確保してから [l, r) 内の境界を消す。
        auto right = runs_.lower_bound(r);
        if (r < hi_ && (right == runs_.end() || right->first != r)) {
            right = runs_.emplace_hint(right, r, std::prev(right)->second);
        }
        runs_.erase(runs_.lower_bound(l), right);

        // 左右の値が新しい値と異なるときだけ境界を残す。
        if (right == runs_.begin() || !(std::prev(right)->second == value)) runs_.emplace_hint(right, l, value);
        if (right != runs_.end() && right->second == value) runs_.erase(right);
    }

    // 新しい値と同じ部分も含め、上書き前の区間をすべて通知してから代入する。
    template <class F>
    void assign(long l, long r, T value, F report) {
        for_each(l, r, std::move(report));
        assign(l, r, value);
    }

    void dump() const {
#ifdef LOCAL
        for_each(lo_, hi_, [](long l, long r, const T& value) { std::cerr << '[' << l << ", " << r << ")=" << value << ' '; });
        std::cerr << '\n';
#endif
    }

   private:
    long lo_, hi_;
    std::map<long, T> runs_;
};
