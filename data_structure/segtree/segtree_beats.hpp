#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

// Segment Tree Beats。半開区間 [l, r) への chmin・chmax・加算と区間和。
// 各操作後の要素は long、長さ n と更新回数は int に収まること。総和・遅延加算は符号付き 128 bit。
// 構築時間・空間 O(n+1)、更新は償却 O(log²(n+2))、sum・prod・get は O(log(n+2))。
// all_prod は O(1)。空区間の和は 0、空区間の更新は何もしない。
struct SegTreeBeats {
    explicit SegTreeBeats(const std::vector<long>& a) : n_(int(a.size())), data_(2L * n_) {
        if (n_) build(0, 0, n_, a);
    }

    int size() const { return n_; }
    void chmin(int l, int r, long x) { apply(l, r, x, Cap); }    // a[i] <- min(a[i], x)
    void chmax(int l, int r, long x) { apply(l, r, x, Floor); }  // a[i] <- max(a[i], x)
    void add(int l, int r, long x) { apply(l, r, x, Add); }

    __int128_t sum(int l, int r) {
        assert(0 <= l && l <= r && r <= n_);
        return l == r ? 0 : query(0, 0, n_, l, r);
    }
    __int128_t prod(int l, int r) { return sum(l, r); }
    __int128_t all_prod() const { return n_ ? data_[0].sum : 0; }
    long get(int p) {
        assert(0 <= p && p < n_);
        return long(sum(p, p + 1));
    }

    void dump() const {
#ifdef LOCAL
        auto copy = *this;
        std::cerr << '[';
        for (int i = 0; i < n_; ++i) {
            if (i) std::cerr << ' ';
            std::cerr << copy.get(i);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    using Wide = __int128_t;
    static constexpr Wide inf = Wide(1) << 110;
    enum Op { Cap, Floor, Add };
    struct Node {
        Wide sum = 0, lazy = 0;
        Wide lo = 0, lo2 = inf, hi = 0, hi2 = -inf;  // 異なる値の最小・2 番目、最大・2 番目
        int nlo = 1, nhi = 1;

        void shift(Wide x, int len) {
            sum += x * len;
            lazy += x;
            lo += x;
            hi += x;
            if (lo2 != inf) lo2 += x;
            if (hi2 != -inf) hi2 += x;
        }

        // 最大値だけが変わる場合。異なる値が 1 種類または 2 種類なら最小側も更新する。
        void cap(Wide x) {
            assert(hi2 < x && x < hi);
            sum += (x - hi) * nhi;
            if (lo == hi) lo = x;
            if (lo2 == hi) lo2 = x;
            hi = x;
        }
        void floor(Wide x) {
            assert(lo < x && x < lo2);
            sum += (x - lo) * nlo;
            if (hi == lo) hi = x;
            if (hi2 == lo) hi2 = x;
            lo = x;
        }
    };
    int n_;
    std::vector<Node> data_;

    // 先行順で詰める。左の子は k+1、左の葉数が d なら右の子は k+2d。
    void pull(long k, long right) {
        Node& v = data_[k];
        const Node& a = data_[k + 1];
        const Node& b = data_[right];
        v.sum = a.sum + b.sum;
        v.lo = std::min(a.lo, b.lo);
        v.hi = std::max(a.hi, b.hi);
        v.lo2 = std::min(a.lo == v.lo ? a.lo2 : a.lo, b.lo == v.lo ? b.lo2 : b.lo);
        v.hi2 = std::max(a.hi == v.hi ? a.hi2 : a.hi, b.hi == v.hi ? b.hi2 : b.hi);
        v.nlo = (a.lo == v.lo ? a.nlo : 0) + (b.lo == v.lo ? b.nlo : 0);
        v.nhi = (a.hi == v.hi ? a.nhi : 0) + (b.hi == v.hi ? b.nhi : 0);
    }

    void push(long k, int left_len, int right_len) {
        Node& v = data_[k];
        auto pass = [&](Node& child, int len) {
            if (v.lazy) child.shift(v.lazy, len);
            if (child.hi > v.hi) child.cap(v.hi);
            if (child.lo < v.lo) child.floor(v.lo);
        };
        pass(data_[k + 1], left_len);
        pass(data_[k + 2L * left_len], right_len);
        v.lazy = 0;
    }

    void build(long k, int l, int r, const std::vector<long>& a) {
        if (r - l == 1) {
            data_[k].sum = data_[k].lo = data_[k].hi = a[l];
            return;
        }
        int m = l + (r - l) / 2;
        long right = k + 2L * (m - l);
        build(k + 1, l, m, a);
        build(right, m, r, a);
        pull(k, right);
    }

    void apply(int l, int r, long x, Op op) {
        assert(0 <= l && l <= r && r <= n_);
        if (l < r) update(0, 0, n_, l, r, x, op);
    }
    void update(long k, int l, int r, int a, int b, Wide x, Op op) {
        Node& v = data_[k];
        if ((op == Cap && v.hi <= x) || (op == Floor && v.lo >= x)) return;
        if (a <= l && r <= b) {
            if (op == Cap && v.hi2 < x) return v.cap(x);
            if (op == Floor && v.lo2 > x) return v.floor(x);
            if (op == Add) {
                assert(v.lo + x >= std::numeric_limits<long>::min());
                assert(v.hi + x <= std::numeric_limits<long>::max());
                return v.shift(x, r - l);
            }
        }
        int m = l + (r - l) / 2;
        long right = k + 2L * (m - l);
        push(k, m - l, r - m);
        if (a < m) update(k + 1, l, m, a, b, x, op);
        if (m < b) update(right, m, r, a, b, x, op);
        pull(k, right);
    }
    Wide query(long k, int l, int r, int a, int b) {
        if (a <= l && r <= b) return data_[k].sum;
        int m = l + (r - l) / 2;
        push(k, m - l, r - m);
        Wide ans = 0;
        if (a < m) ans += query(k + 1, l, m, a, b);
        if (m < b) ans += query(k + 2L * (m - l), m, r, a, b);
        return ans;
    }
};
