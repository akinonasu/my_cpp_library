#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "../data_structure/fenwick_tree.hpp"

namespace internal {

#ifdef LOCAL
inline void debug_print(std::ostream& os, __int128_t x) {
    if (x == 0) {
        os << '0';
        return;
    }
    if (x < 0) {
        os << '-';
        x = -x;
    }
    std::string s;
    while (x > 0) {
        s.push_back(static_cast<char>('0' + x % 10));
        x /= 10;
    }
    std::reverse(s.begin(), s.end());
    os << s;
}

template <class T>
void debug_print(std::ostream& os, const T& x) {
    os << x;
}
#endif

struct CoordCompress {
    std::vector<long> xs;

    void add(long x) { xs.push_back(x); }

    void build() {
        std::sort(xs.begin(), xs.end());
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
    }

    int id(long x) const { return std::lower_bound(xs.begin(), xs.end(), x) - xs.begin(); }

    int size() const { return int(xs.size()); }
};

}  // namespace internal

// 静的 2D 点群に対する矩形和 [xl, xr) x [yl, yr) または x <= X, y >= Y の点の重みの和
// 計算量: 時間 O((N + Q) log(N + Q + 1)), 空間 O(N + Q) (N: 点数, Q: クエリ数)
// 事前条件: T は +, -, T{} を持つ可換群。xl <= xr かつ yl <= yr。
template <class T = long>
struct RectangleSum {
    void add_point(long x, long y, T w = T{1}) { points_.push_back({x, y, w}); }

    int add_query(long xl, long xr, long yl, long yr) {
        assert(xl <= xr && yl <= yr);
        int id = int(queries_.size());
        queries_.push_back({xl, xr, yl, yr, false});
        return id;
    }

    // x <= x_max かつ y >= y_min の点の重みの和。両端を含む。座標は long 全域。
    // add_query と同じ順でクエリ ID を返す。登録は償却 O(1)。
    int add_query_le_ge(long x_max, long y_min) {
        int id = int(queries_.size());
        queries_.push_back({0, x_max, y_min, 0, true});
        return id;
    }

    std::vector<T> solve() const {
        int q = int(queries_.size());
        std::vector<T> ans(q, T{});
        if (points_.empty() || queries_.empty()) return ans;

        internal::CoordCompress cy;
        for (const auto& p : points_)
            cy.add(p.y);
        cy.build();

        // 同じ x では半開区間の端点（点の x < 端点）を、閉じた上限（点の x <= 上限）より先に処理する。
        enum class Kind { subtract, add, add_inclusive };
        struct Event {
            long x;
            int id;
            Kind kind;
            int yl_id;
            int yr_id;
        };
        std::vector<Event> events;
        events.reserve(2L * q);
        for (int i = 0; i < q; ++i) {
            const auto& qr = queries_[i];
            if (qr.le_ge) {
                int yl_id = cy.id(qr.yl);
                if (yl_id < cy.size()) events.push_back({qr.xr, i, Kind::add_inclusive, yl_id, cy.size()});
                continue;
            }
            if (qr.xl == qr.xr || qr.yl == qr.yr) continue;
            int yl_id = cy.id(qr.yl);
            int yr_id = cy.id(qr.yr);
            if (yl_id == yr_id) continue;
            events.push_back({qr.xl, i, Kind::subtract, yl_id, yr_id});
            events.push_back({qr.xr, i, Kind::add, yl_id, yr_id});
        }
        std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
            return a.x != b.x ? a.x < b.x : (a.kind == Kind::add_inclusive) < (b.kind == Kind::add_inclusive);
        });

        struct P {
            long x;
            int y_id;
            T w;
        };
        std::vector<P> pts;
        pts.reserve(points_.size());
        for (const auto& p : points_) {
            pts.push_back({p.x, cy.id(p.y), p.w});
        }
        std::sort(pts.begin(), pts.end(), [](const P& a, const P& b) { return a.x < b.x; });

        FenwickTree<T> fw(cy.size());
        int idx = 0;
        int n = int(pts.size());
        for (const auto& ev : events) {
            while (idx < n && (pts[idx].x < ev.x || (ev.kind == Kind::add_inclusive && pts[idx].x == ev.x))) {
                fw.add(pts[idx].y_id, pts[idx].w);
                ++idx;
            }
            T val = fw.sum(ev.yl_id, ev.yr_id);
            if (ev.kind == Kind::subtract)
                ans[ev.id] -= val;
            else
                ans[ev.id] += val;
        }
        return ans;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "RectangleSum(points=" << points_.size() << ", queries=" << queries_.size() << ")\n";
        for (int i = 0; i < int(points_.size()); ++i) {
            std::cerr << "  pt[" << i << "]: (" << points_[i].x << ", " << points_[i].y << ") w=";
            internal::debug_print(std::cerr, points_[i].w);
            std::cerr << "\n";
        }
        for (int i = 0; i < int(queries_.size()); ++i) {
            const auto& qr = queries_[i];
            std::cerr << "  qr[" << i << "]: ";
            if (qr.le_ge)
                std::cerr << "x <= " << qr.xr << ", y >= " << qr.yl << '\n';
            else
                std::cerr << '[' << qr.xl << ", " << qr.xr << ") x [" << qr.yl << ", " << qr.yr << ")\n";
        }
#endif
    }

   private:
    struct Point {
        long x, y;
        T w;
    };
    struct Query {
        long xl, xr, yl, yr;
        bool le_ge;  // 真なら xr は x の閉じた上限、yl は y の閉じた下限。xl, yr は未使用。
    };
    std::vector<Point> points_;
    std::vector<Query> queries_;
};

// 静的 2D 矩形加算 [xl, xr) x [yl, yr) に対する点取得
// 計算量: 時間 O((N + Q) log Q), 空間 O(N + Q) (N: 矩形数, Q: クエリ数)
// 事前条件: T は +, -, T{} を持つ可換群。xl <= xr かつ yl <= yr。
template <class T = long>
struct RectangleAddPointGet {
    void add_rect(long xl, long xr, long yl, long yr, T w = T{1}) {
        assert(xl <= xr && yl <= yr);
        if (xl == xr || yl == yr) return;
        rects_.push_back({xl, xr, yl, yr, w});
    }

    int add_query(long x, long y) {
        int id = int(queries_.size());
        queries_.push_back({x, y});
        return id;
    }

    std::vector<T> solve() const {
        int q = int(queries_.size());
        std::vector<T> ans(q, T{});
        if (rects_.empty() || queries_.empty()) return ans;

        internal::CoordCompress cy;
        for (const auto& qr : queries_)
            cy.add(qr.y);
        cy.build();
        int m = cy.size();

        struct Event {
            long x;
            int yl_id;
            int yr_id;
            T w;
        };
        std::vector<Event> events;
        events.reserve(2 * rects_.size());
        for (const auto& r : rects_) {
            int yl_id = cy.id(r.yl);
            int yr_id = cy.id(r.yr);
            if (yl_id == yr_id) continue;
            events.push_back({r.xl, yl_id, yr_id, r.w});
            events.push_back({r.xr, yl_id, yr_id, -r.w});
        }
        std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.x < b.x; });

        struct Q {
            long x;
            int y_id;
            int id;
        };
        std::vector<Q> qs;
        qs.reserve(q);
        for (int i = 0; i < q; ++i) {
            qs.push_back({queries_[i].x, cy.id(queries_[i].y), i});
        }
        std::sort(qs.begin(), qs.end(), [](const Q& a, const Q& b) { return a.x < b.x; });

        FenwickTree<T> fw(m);
        int idx = 0;
        int n_ev = int(events.size());
        for (const auto& qr : qs) {
            while (idx < n_ev && events[idx].x <= qr.x) {
                fw.add(events[idx].yl_id, events[idx].w);
                if (events[idx].yr_id < m) {
                    fw.add(events[idx].yr_id, -events[idx].w);
                }
                ++idx;
            }
            ans[qr.id] = fw.sum(qr.y_id + 1);
        }
        return ans;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "RectangleAddPointGet(rects=" << rects_.size() << ", queries=" << queries_.size() << ")\n";
        for (int i = 0; i < int(rects_.size()); ++i) {
            std::cerr << "  rect[" << i << "]: [" << rects_[i].xl << ", " << rects_[i].xr << ") x [" << rects_[i].yl << ", " << rects_[i].yr
                      << ") w=";
            internal::debug_print(std::cerr, rects_[i].w);
            std::cerr << "\n";
        }
        for (int i = 0; i < int(queries_.size()); ++i) {
            std::cerr << "  qr[" << i << "]: (" << queries_[i].x << ", " << queries_[i].y << ")\n";
        }
#endif
    }

   private:
    struct Rect {
        long xl, xr, yl, yr;
        T w;
    };
    struct Query {
        long x, y;
    };
    std::vector<Rect> rects_;
    std::vector<Query> queries_;
};

// 重み付き矩形群とクエリ矩形 [xl, xr) x [yl, yr) の共通面積の重み付き和
// 計算量: 時間 O((N + Q) log N), 空間 O(N + Q) (N: 矩形数, Q: クエリ数)
// 事前条件: xl <= xr かつ yl <= yr。最終結果が型 T に収まること。
template <class T = long>
struct RectangleIntersectionAreaSum {
    void add_rect(long xl, long xr, long yl, long yr, T w = T{1}) {
        assert(xl <= xr && yl <= yr);
        if (xl == xr || yl == yr) return;
        rects_.push_back({xl, xr, yl, yr, w});
    }

    int add_query(long xl, long xr, long yl, long yr) {
        assert(xl <= xr && yl <= yr);
        int id = int(queries_.size());
        queries_.push_back({xl, xr, yl, yr});
        return id;
    }

    std::vector<T> solve() const {
        int q = int(queries_.size());
        std::vector<T> ans(q, T{});
        if (rects_.empty() || queries_.empty()) return ans;

        internal::CoordCompress cy;
        for (const auto& r : rects_) {
            cy.add(r.yl);
            cy.add(r.yr);
        }
        cy.build();

        struct Coeff {
            __int128_t xy = 0, x = 0, y = 0, c = 0;
            Coeff& operator+=(const Coeff& o) {
                xy += o.xy;
                x += o.x;
                y += o.y;
                c += o.c;
                return *this;
            }
            Coeff& operator-=(const Coeff& o) {
                xy -= o.xy;
                x -= o.x;
                y -= o.y;
                c -= o.c;
                return *this;
            }
        };

        struct Pt {
            long x;
            int y_id;
            Coeff val;
        };
        std::vector<Pt> pts;
        pts.reserve(4 * rects_.size());
        for (const auto& r : rects_) {
            __int128_t w = static_cast<__int128_t>(r.w);
            __int128_t x1 = r.xl, x2 = r.xr, y1 = r.yl, y2 = r.yr;
            int y1_id = cy.id(r.yl);
            int y2_id = cy.id(r.yr);
            pts.push_back({r.xl, y1_id, {w, -w * y1, -w * x1, w * x1 * y1}});
            pts.push_back({r.xr, y1_id, {-w, w * y1, w * x2, -w * x2 * y1}});
            pts.push_back({r.xl, y2_id, {-w, w * y2, w * x1, -w * x1 * y2}});
            pts.push_back({r.xr, y2_id, {w, -w * y2, -w * x2, w * x2 * y2}});
        }
        std::sort(pts.begin(), pts.end(), [](const Pt& a, const Pt& b) { return a.x < b.x; });

        struct Event {
            long x;
            long y;
            int y_id;
            int qid;
            int sign;
        };
        std::vector<Event> events;
        events.reserve(4L * q);
        for (int i = 0; i < q; ++i) {
            const auto& qr = queries_[i];
            if (qr.xl == qr.xr || qr.yl == qr.yr) continue;
            int yl_id = cy.id(qr.yl);
            int yr_id = cy.id(qr.yr);
            events.push_back({qr.xr, qr.yr, yr_id, i, 1});
            events.push_back({qr.xl, qr.yr, yr_id, i, -1});
            events.push_back({qr.xr, qr.yl, yl_id, i, -1});
            events.push_back({qr.xl, qr.yl, yl_id, i, 1});
        }
        std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.x < b.x; });

        std::vector<__int128_t> res(q, 0);
        FenwickTree<Coeff> fw(cy.size());
        int idx = 0;
        int n_pts = int(pts.size());
        for (const auto& ev : events) {
            while (idx < n_pts && pts[idx].x < ev.x) {
                fw.add(pts[idx].y_id, pts[idx].val);
                ++idx;
            }
            Coeff s = fw.sum(ev.y_id);
            __int128_t vx = ev.x, vy = ev.y;
            __int128_t val = s.xy * vx * vy + s.x * vx + s.y * vy + s.c;
            res[ev.qid] += ev.sign * val;
        }

        for (int i = 0; i < q; ++i) {
            ans[i] = static_cast<T>(res[i]);
        }
        return ans;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "RectangleIntersectionAreaSum(rects=" << rects_.size() << ", queries=" << queries_.size() << ")\n";
        for (int i = 0; i < int(rects_.size()); ++i) {
            std::cerr << "  rect[" << i << "]: [" << rects_[i].xl << ", " << rects_[i].xr << ") x [" << rects_[i].yl << ", " << rects_[i].yr
                      << ") w=";
            internal::debug_print(std::cerr, rects_[i].w);
            std::cerr << "\n";
        }
        for (int i = 0; i < int(queries_.size()); ++i) {
            std::cerr << "  qr[" << i << "]: [" << queries_[i].xl << ", " << queries_[i].xr << ") x [" << queries_[i].yl << ", "
                      << queries_[i].yr << ")\n";
        }
#endif
    }

   private:
    struct Rect {
        long xl, xr, yl, yr;
        T w;
    };
    struct Query {
        long xl, xr, yl, yr;
    };
    std::vector<Rect> rects_;
    std::vector<Query> queries_;
};

// オフライン動的点加算・矩形和 [xl, xr) x [yl, yr)
// 計算量: 時間 O((N + Q) log^2 N), 空間 O(N log N) (N: 点加算数, Q: 矩形和数)
// 事前条件: T は +, -, T{} を持つ可換群。xl <= xr かつ yl <= yr。
template <class T = long>
struct PointAddRectangleSum {
    void add_point(long x, long y, T w = T{1}) { ops_.push_back({0, x, 0, y, 0, w}); }

    int add_query(long xl, long xr, long yl, long yr) {
        assert(xl <= xr && yl <= yr);
        int id = q_cnt_++;
        ops_.push_back({1, xl, xr, yl, yr, T{}});
        return id;
    }

    std::vector<T> solve() const {
        std::vector<T> ans;
        ans.reserve(q_cnt_);
        if (q_cnt_ == 0) return ans;

        internal::CoordCompress cx;
        for (const auto& op : ops_) {
            if (op.type == 0) cx.add(op.x1);
        }
        cx.build();
        int nx = cx.size();
        if (nx == 0) {
            ans.assign(q_cnt_, T{});
            return ans;
        }

        std::vector<std::vector<long>> ys(nx + 1);
        for (const auto& op : ops_) {
            if (op.type == 0) {
                int xi = cx.id(op.x1);
                for (int i = xi + 1; i <= nx; i += i & -i) {
                    ys[i].push_back(op.y1);
                }
            }
        }

        std::vector<FenwickTree<T>> fws(nx + 1);
        for (int i = 1; i <= nx; ++i) {
            std::sort(ys[i].begin(), ys[i].end());
            ys[i].erase(std::unique(ys[i].begin(), ys[i].end()), ys[i].end());
            fws[i] = FenwickTree<T>(int(ys[i].size()));
        }

        auto get_prefix = [&](long x, long yl, long yr) {
            T res{};
            int xi = cx.id(x);
            for (int i = xi; i > 0; i -= i & -i) {
                int l = std::lower_bound(ys[i].begin(), ys[i].end(), yl) - ys[i].begin();
                int r = std::lower_bound(ys[i].begin(), ys[i].end(), yr) - ys[i].begin();
                res += fws[i].sum(l, r);
            }
            return res;
        };

        for (const auto& op : ops_) {
            if (op.type == 0) {
                int xi = cx.id(op.x1);
                for (int i = xi + 1; i <= nx; i += i & -i) {
                    int yi = std::lower_bound(ys[i].begin(), ys[i].end(), op.y1) - ys[i].begin();
                    fws[i].add(yi, op.w);
                }
            } else {
                if (op.x1 == op.x2 || op.y1 == op.y2) {
                    ans.push_back(T{});
                } else {
                    ans.push_back(get_prefix(op.x2, op.y1, op.y2) - get_prefix(op.x1, op.y1, op.y2));
                }
            }
        }
        return ans;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "PointAddRectangleSum(ops=" << ops_.size() << ", queries=" << q_cnt_ << ")\n";
        for (int i = 0; i < int(ops_.size()); ++i) {
            const auto& op = ops_[i];
            if (op.type == 0) {
                std::cerr << "  op[" << i << "]: add (" << op.x1 << ", " << op.y1 << ") w=";
                internal::debug_print(std::cerr, op.w);
                std::cerr << "\n";
            } else {
                std::cerr << "  op[" << i << "]: sum [" << op.x1 << ", " << op.x2 << ") x [" << op.y1 << ", " << op.y2 << ")\n";
            }
        }
#endif
    }

   private:
    struct Op {
        int type;  // 0: add_point, 1: add_query
        long x1, x2, y1, y2;
        T w;
    };
    std::vector<Op> ops_;
    int q_cnt_ = 0;
};

// 複数の矩形 [xl, xr) x [yl, yr) の和集合の面積
// 計算量: 時間 O(N log N), 空間 O(N) (N: 矩形数)
// 事前条件: xl <= xr かつ yl <= yr。面積が型 T に収まること。
template <class T = long>
struct RectangleUnion {
    void add_rect(long xl, long xr, long yl, long yr) {
        assert(xl <= xr && yl <= yr);
        if (xl == xr || yl == yr) return;
        rects_.push_back({xl, xr, yl, yr});
    }

    T area() const {
        if (rects_.empty()) return T{};

        internal::CoordCompress cy;
        for (const auto& r : rects_) {
            cy.add(r.yl);
            cy.add(r.yr);
        }
        cy.build();
        int m = cy.size() - 1;

        struct Event {
            long x;
            int l;
            int r;
            int val;
        };
        std::vector<Event> events;
        events.reserve(2 * rects_.size());
        for (const auto& r : rects_) {
            int l = cy.id(r.yl);
            int r_id = cy.id(r.yr);
            events.push_back({r.xl, l, r_id, 1});
            events.push_back({r.xr, l, r_id, -1});
        }
        std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.x < b.x; });

        std::vector<int> cnt(4L * m + 4, 0);
        std::vector<T> len(4L * m + 4, T{});
        auto add = [&](auto& self, int ql, int qr, int val, int k, int l, int r) -> void {
            if (qr <= l || r <= ql) return;
            if (ql <= l && r <= qr) {
                cnt[k] += val;
            } else {
                int mid = l + (r - l) / 2;
                self(self, ql, qr, val, 2 * k, l, mid);
                self(self, ql, qr, val, 2 * k + 1, mid, r);
            }
            if (cnt[k] > 0) {
                len[k] = static_cast<T>(cy.xs[r]) - static_cast<T>(cy.xs[l]);
            } else if (r - l == 1) {
                len[k] = T{};
            } else {
                len[k] = len[2 * k] + len[2 * k + 1];
            }
        };

        T ans{};
        long prev_x = events[0].x;
        for (const auto& ev : events) {
            if (ev.x > prev_x) {
                ans += (static_cast<T>(ev.x) - static_cast<T>(prev_x)) * len[1];
                prev_x = ev.x;
            }
            add(add, ev.l, ev.r, ev.val, 1, 0, m);
        }
        return ans;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "RectangleUnion(rects=" << rects_.size() << ")\n";
        for (int i = 0; i < int(rects_.size()); ++i) {
            std::cerr << "  rect[" << i << "]: [" << rects_[i].xl << ", " << rects_[i].xr << ") x [" << rects_[i].yl << ", " << rects_[i].yr
                      << ")\n";
        }
#endif
    }

   private:
    struct Rect {
        long xl, xr, yl, yr;
    };
    std::vector<Rect> rects_;
};

// 重み付き矩形 [xl, xr) x [yl, yr) の重なり和の最大値
// 計算量: 時間 O(N log N), 空間 O(N) (N: 矩形数)
// 事前条件: T は +, <, T{} を持つ型。xl <= xr かつ yl <= yr。
template <class T = long>
struct RectangleMaxOverlap {
    void add_rect(long xl, long xr, long yl, long yr, T w = T{1}) {
        assert(xl <= xr && yl <= yr);
        if (xl == xr || yl == yr) return;
        rects_.push_back({xl, xr, yl, yr, w});
    }

    T max_overlap() const {
        if (rects_.empty()) return T{};

        internal::CoordCompress cy;
        for (const auto& r : rects_) {
            cy.add(r.yl);
            cy.add(r.yr);
        }
        cy.build();
        int m = cy.size() - 1;

        struct Event {
            long x;
            int l;
            int r;
            T w;
        };
        std::vector<Event> events;
        events.reserve(2 * rects_.size());
        for (const auto& r : rects_) {
            int l = cy.id(r.yl);
            int r_id = cy.id(r.yr);
            events.push_back({r.xl, l, r_id, r.w});
            events.push_back({r.xr, l, r_id, -r.w});
        }
        std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.x < b.x; });

        std::vector<T> mx(4L * m + 4, T{}), lazy(4L * m + 4, T{});
        auto push = [&](int k) {
            if (lazy[k] != T{}) {
                for (int c : {2 * k, 2 * k + 1}) {
                    mx[c] += lazy[k];
                    lazy[c] += lazy[k];
                }
                lazy[k] = T{};
            }
        };
        auto add = [&](auto& self, int ql, int qr, T val, int k, int l, int r) -> void {
            if (qr <= l || r <= ql) return;
            if (ql <= l && r <= qr) {
                mx[k] += val;
                lazy[k] += val;
                return;
            }
            push(k);
            int mid = l + (r - l) / 2;
            self(self, ql, qr, val, 2 * k, l, mid);
            self(self, ql, qr, val, 2 * k + 1, mid, r);
            mx[k] = std::max(mx[2 * k], mx[2 * k + 1]);
        };

        T ans{};
        int n_ev = int(events.size());
        for (int i = 0; i < n_ev;) {
            long x = events[i].x;
            while (i < n_ev && events[i].x == x) {
                add(add, events[i].l, events[i].r, events[i].w, 1, 0, m);
                ++i;
            }
            ans = std::max(ans, mx[1]);
        }
        return ans;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "RectangleMaxOverlap(rects=" << rects_.size() << ")\n";
        for (int i = 0; i < int(rects_.size()); ++i) {
            std::cerr << "  rect[" << i << "]: [" << rects_[i].xl << ", " << rects_[i].xr << ") x [" << rects_[i].yl << ", " << rects_[i].yr
                      << ") w=";
            internal::debug_print(std::cerr, rects_[i].w);
            std::cerr << "\n";
        }
#endif
    }

   private:
    struct Rect {
        long xl, xr, yl, yr;
        T w;
    };
    std::vector<Rect> rects_;
};
