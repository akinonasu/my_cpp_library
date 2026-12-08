#pragma once

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <tuple>
#include <utility>
#include <vector>

// 重み付き半開区間 [l, r) の被覆数・重み和・被覆長・交差数を求める。
// l <= r とし、空区間の追加は無視し、空区間へのクエリは 0 を返す。
// デフォルト構築後と区間の追加後は、クエリの前に build() を呼ぶ。配列からの構築では呼び出し済み。
// 各点の被覆重み和、各端点までの累積被覆長・累積重み付き長さ、クエリ結果は long に収まること。
// 区間数を N として add は償却 O(1)、構築は O(N log N)、各クエリは O(log(N + 1))、空間は O(N)。
struct IntervalOverlap {
    IntervalOverlap() = default;

    explicit IntervalOverlap(const std::vector<std::pair<long, long>>& intervals) {
        reserve(int(intervals.size()));
        for (auto [l, r] : intervals) add(l, r);
        build();
    }

    explicit IntervalOverlap(const std::vector<std::tuple<long, long, long>>& intervals) {
        reserve(int(intervals.size()));
        for (auto [l, r, w] : intervals) add(l, r, w);
        build();
    }

    void reserve(int n) {
        assert(n >= 0);
        events_.reserve(2L * n);
    }

    void add(long l, long r, long w = 1) {
        assert(l <= r);
        if (l == r) return;
        events_.insert(events_.end(), {{l, w, true}, {r, w, false}});
        built_ = false;
    }

    void build() {
        built_ = false;
        std::ranges::sort(events_, {}, &Event::x);
        states_.clear();
        states_.emplace_back();  // 最初の端点より左の状態
        auto it = events_.begin();
        while (it != events_.end()) {
            long x = it->x;
            State s = states_.back();
            s.pref_overlap = s.overlap_until(x);
            s.pref_union = s.union_until(x);
            s.x = x;
            do {
                if (it->start) {
                    ++s.starts;
                    s.start_weight += it->weight;
                } else {
                    ++s.ends;
                    s.end_weight += it->weight;
                }
                ++it;
            } while (it != events_.end() && it->x == x);
            states_.push_back(s);
        }
        built_ = true;
    }

    // (-∞, x) と各区間の重なり長さの重み付き総和
    long pref_overlap(long x) const { return at(x).overlap_until(x); }

    // (-∞, x) のうち、少なくとも 1 区間に覆われる長さ
    long pref_union(long x) const { return at(x).union_until(x); }

    // [l, r) と各区間の重なり長さの重み付き総和
    long overlap_sum(long l, long r) const {
        assert(l <= r);
        return pref_overlap(r) - pref_overlap(l);
    }

    // [l, r) のうち、少なくとも 1 区間に覆われる長さ
    long union_len(long l, long r) const {
        assert(l <= r);
        return pref_union(r) - pref_union(l);
    }

    // 点 x を覆う区間の個数・重み和
    int count_at(long x) const { return at(x).count(); }
    long weight_at(long x) const { return at(x).weight(); }

    // [l, r) と正の長さで交わる区間は、r 未満で始まった区間から l 以下で終わった区間を除いたもの。
    int intersect_count(long l, long r) const {
        assert(built_ && l <= r);
        if (l == r) return 0;
        return before(r).starts - at(l).ends;
    }

    long intersect_weight(long l, long r) const {
        assert(built_ && l <= r);
        if (l == r) return 0;
        return long(before(r).start_weight - at(l).end_weight);
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "[IntervalOverlap] built=" << built_ << ", intervals=" << events_.size() / 2 << '\n';
        if (!built_) return;
        for (auto it = states_.begin() + 1; it != states_.end(); ++it) {
            std::cerr << "  [" << it->x << ", ";
            if (it + 1 == states_.end()) {
                std::cerr << "inf): ";
            } else {
                std::cerr << (it + 1)->x << "): cnt=" << it->count() << ", slope_w=" << it->weight() << ", ";
            }
            std::cerr << "pref_w=" << it->pref_overlap << ", pref_u=" << it->pref_union << '\n';
        }
#endif
    }

   private:
    struct Event {
        long x, weight;
        bool start;
    };

    struct State {
        long x = 0, pref_overlap = 0, pref_union = 0;
        int starts = 0, ends = 0;
        __int128_t start_weight = 0, end_weight = 0;

        int count() const { return starts - ends; }
        long weight() const { return long(start_weight - end_weight); }

        long overlap_until(long r) const {
            return long(pref_overlap + (__int128_t(r) - x) * weight());
        }

        long union_until(long r) const {
            return count() > 0 ? long(pref_union + (__int128_t(r) - x)) : pref_union;
        }
    };

    std::vector<Event> events_;
    std::vector<State> states_;
    bool built_ = false;

    const State& at(long x) const {
        assert(built_);
        return *(std::ranges::upper_bound(states_.begin() + 1, states_.end(), x, {}, &State::x) - 1);
    }

    const State& before(long x) const {
        assert(built_);
        return *(std::ranges::lower_bound(states_.begin() + 1, states_.end(), x, {}, &State::x) - 1);
    }
};
