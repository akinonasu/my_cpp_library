#pragma once

#include <algorithm>
#include <cassert>
#include <iostream>
#include <tuple>
#include <utility>
#include <vector>

// 1次元区間（タイル）の重なり・被覆長・交差数クエリを処理するデータ構造
//
// 計算量:
//   - 構築 (build): O(M log M)  (M は区間数)
//   - 各クエリ:     O(log M)
//   - 空間計算量:   O(M)
//
// 事前条件:
//   - すべての区間 [l, r) は半開区間かつ l <= r であること（l == r は無視される）。
//   - add() を使用した場合、クエリ呼び出し前に必ず build() を呼ぶこと。
struct IntervalOverlap {
    IntervalOverlap() = default;

    explicit IntervalOverlap(const std::vector<std::pair<long, long>>& intervals) {
        reserve(std::ssize(intervals));
        for (const auto& [l, r] : intervals) {
            add(l, r);
        }
        build();
    }

    explicit IntervalOverlap(const std::vector<std::tuple<long, long, long>>& intervals) {
        reserve(std::ssize(intervals));
        for (const auto& [l, r, w] : intervals) {
            add(l, r, w);
        }
        build();
    }

    void reserve(long n) { intervals_.reserve(n); }

    // 区間 [l, r) に重み w を加算する
    void add(long l, long r, long w = 1) {
        assert(l <= r);
        built_ = false;
        if (l == r) return;
        intervals_.push_back({l, r, w});
    }

    // 累積情報を構築する
    void build() {
        long m = std::ssize(intervals_);
        xs_.clear();
        segs_.clear();
        start_x_.clear();
        end_x_.clear();
        start_pref_w_.assign(m + 1, 0);
        end_pref_w_.assign(m + 1, 0);

        if (m == 0) {
            built_ = true;
            return;
        }

        xs_.reserve(2 * m);
        std::vector<std::pair<long, long>> starts;
        std::vector<std::pair<long, long>> ends;
        starts.reserve(m);
        ends.reserve(m);

        for (const auto& iv : intervals_) {
            xs_.push_back(iv.l);
            xs_.push_back(iv.r);
            starts.emplace_back(iv.l, iv.w);
            ends.emplace_back(iv.r, iv.w);
        }

        std::sort(xs_.begin(), xs_.end());
        xs_.erase(std::unique(xs_.begin(), xs_.end()), xs_.end());

        long k = std::ssize(xs_);
        segs_.assign(k, {0, 0, 0, 0});

        for (const auto& iv : intervals_) {
            long li = std::lower_bound(xs_.begin(), xs_.end(), iv.l) - xs_.begin();
            long ri = std::lower_bound(xs_.begin(), xs_.end(), iv.r) - xs_.begin();
            segs_[li].slope_w += iv.w;
            segs_[ri].slope_w -= iv.w;
            segs_[li].cnt += 1;
            segs_[ri].cnt -= 1;
        }

        for (long i = 0; i + 1 < k; ++i) {
            if (i > 0) {
                segs_[i].slope_w += segs_[i - 1].slope_w;
                segs_[i].cnt += segs_[i - 1].cnt;
            }
            long dx = xs_[i + 1] - xs_[i];
            segs_[i + 1].pref_w = segs_[i].pref_w + segs_[i].slope_w * dx;
            segs_[i + 1].pref_u = segs_[i].pref_u + (segs_[i].cnt > 0 ? dx : 0);
        }
        segs_[k - 1].slope_w = 0;
        segs_[k - 1].cnt = 0;

        std::sort(starts.begin(), starts.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
        std::sort(ends.begin(), ends.end(), [](const auto& a, const auto& b) { return a.first < b.first; });

        start_x_.reserve(m);
        end_x_.reserve(m);
        for (long i = 0; i < m; ++i) {
            start_x_.push_back(starts[i].first);
            start_pref_w_[i + 1] = start_pref_w_[i] + starts[i].second;
            end_x_.push_back(ends[i].first);
            end_pref_w_[i + 1] = end_pref_w_[i] + ends[i].second;
        }

        built_ = true;
    }

    // (-inf, x) における各区間との重なり長さの重み付き総和
    long pref_overlap(long x) const {
        assert(built_);
        if (xs_.empty()) return 0;
        long idx = std::upper_bound(xs_.begin(), xs_.end(), x) - xs_.begin() - 1;
        if (idx < 0) return 0;
        return segs_[idx].pref_w + segs_[idx].slope_w * (x - xs_[idx]);
    }

    // (-inf, x) における和集合長（1つ以上の区間に覆われている長さ）
    long pref_union(long x) const {
        assert(built_);
        if (xs_.empty()) return 0;
        long idx = std::upper_bound(xs_.begin(), xs_.end(), x) - xs_.begin() - 1;
        if (idx < 0) return 0;
        return segs_[idx].pref_u + (segs_[idx].cnt > 0 ? x - xs_[idx] : 0);
    }

    // [l, r) と各区間との重なり長さの重み付き総和（重複あり）
    long overlap_sum(long l, long r) const {
        assert(l <= r);
        return pref_overlap(r) - pref_overlap(l);
    }

    // [l, r) のうち少なくとも1つの区間に覆われている長さ（重複なし）
    long union_len(long l, long r) const {
        assert(l <= r);
        return pref_union(r) - pref_union(l);
    }

    // 点 x を覆う区間数（L_i <= x < R_i を満たす個数）
    long count_at(long x) const {
        assert(built_);
        if (xs_.empty()) return 0;
        long idx = std::upper_bound(xs_.begin(), xs_.end(), x) - xs_.begin() - 1;
        if (idx < 0) return 0;
        return segs_[idx].cnt;
    }

    // 点 x を覆う区間の重みの総和（L_i <= x < R_i を満たす重み和）
    long weight_at(long x) const {
        assert(built_);
        if (xs_.empty()) return 0;
        long idx = std::upper_bound(xs_.begin(), xs_.end(), x) - xs_.begin() - 1;
        if (idx < 0) return 0;
        return segs_[idx].slope_w;
    }

    // [l, r) と正の長さで交わる区間の個数
    long intersect_count(long l, long r) const {
        assert(built_);
        assert(l <= r);
        if (l == r || intervals_.empty()) return 0;
        long idx_right = std::lower_bound(start_x_.begin(), start_x_.end(), r) - start_x_.begin();
        long c_left = std::upper_bound(end_x_.begin(), end_x_.end(), l) - end_x_.begin();
        return idx_right - c_left;
    }

    // [l, r) と正の長さで交わる区間の重みの総和
    long intersect_weight(long l, long r) const {
        assert(built_);
        assert(l <= r);
        if (l == r || intervals_.empty()) return 0;
        long idx_right = std::lower_bound(start_x_.begin(), start_x_.end(), r) - start_x_.begin();
        long c_left = std::upper_bound(end_x_.begin(), end_x_.end(), l) - end_x_.begin();
        return start_pref_w_[idx_right] - end_pref_w_[c_left];
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "[IntervalOverlap] built=" << built_ << ", intervals=" << std::ssize(intervals_) << '\n';
        if (!built_) return;
        for (long i = 0; i + 1 < std::ssize(xs_); ++i) {
            std::cerr << "  [" << xs_[i] << ", " << xs_[i + 1] << "): "
                      << "cnt=" << segs_[i].cnt << ", slope_w=" << segs_[i].slope_w << ", pref_w=" << segs_[i].pref_w
                      << ", pref_u=" << segs_[i].pref_u << '\n';
        }
        if (!xs_.empty()) {
            long last = std::ssize(xs_) - 1;
            std::cerr << "  [" << xs_[last] << ", inf): "
                      << "pref_w=" << segs_[last].pref_w << ", pref_u=" << segs_[last].pref_u << '\n';
        }
#endif
    }

   private:
    struct Interval {
        long l;
        long r;
        long w;
    };

    struct Segment {
        long slope_w;
        long cnt;
        long pref_w;
        long pref_u;
    };

    std::vector<Interval> intervals_;
    std::vector<long> xs_;
    std::vector<Segment> segs_;
    std::vector<long> start_x_;
    std::vector<long> end_x_;
    std::vector<long> start_pref_w_;
    std::vector<long> end_pref_w_;
    bool built_ = false;
};
