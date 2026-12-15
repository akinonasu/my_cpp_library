#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
#include "segtree/lazy_segtree.hpp"

// 平面上の点の重みを矩形ごとにアフィン変換し、矩形和を求める遅延伝播付き k-d 木。
// 後で追加する点も含む全座標を入力順に渡す。同じ座標も別の点で、最初は values の個数だけ有効。
// 未追加の点は set で追加するまで変換の対象外。未追加の get と空矩形の和は 0。
// 登録数 n < 2^30。遅延する係数を含む和・積は T に収まること。
// 構築は平均 O(n log(n+1))、空間 O(n)、set・get は O(log(n+1))、apply・sum は O(√n + 1)。
template <class T = long, class Coord = long>
struct RectangleAffineSum {
    explicit RectangleAffineSum(const std::vector<std::pair<Coord, Coord>>& points, const std::vector<T>& values = {})
        : slot_(points.size()), items_(points.size()) {
        assert(points.size() < (1 << 30) && values.size() <= points.size());
        if (points.empty()) return;
        nodes_.resize(4 * (size() / bucket + 1));
        std::vector<int> order(points.size());
        std::iota(order.begin(), order.end(), 0);
        auto build = [&](auto&& self, int k, int l, int r, bool by_y) -> void {
            Node& v = nodes_[k];
            v.l = l;
            v.r = r;
            if (v.small()) {
                for (int j = l; j < r; ++j) {
                    int i = order[j];
                    slot_[i] = j;
                    auto [x, y] = points[i];
                    items_[j] = {x, y, i < int(values.size()) ? SumNode<T>(values[i]) : Ops::e()};
                    Box point{x, y, x, y};
                    v.box = j == l ? point : v.box.join(point);
                    v.val = Ops::op(v.val, items_[j].val);
                }
                return;
            }
            int m = (l + r) / 2;
            std::nth_element(order.begin() + l, order.begin() + m, order.begin() + r, [&](int i, int j) {
                // 片方の座標が同じなら他方の順に分ける。
                auto [x, y] = points[i];
                auto [u, v] = points[j];
                return by_y ? (y != v ? y < v : x < u) : (x != u ? x < u : y < v);
            });
            self(self, 2 * k, l, m, !by_y);
            self(self, 2 * k + 1, m, r, !by_y);
            v.box = nodes_[2 * k].box.join(nodes_[2 * k + 1].box);
            pull(k);
        };
        build(build, 1, 0, int(points.size()), false);
    }

    int size() const { return int(slot_.size()); }

    void set(int i, T w) {
        assert(0 <= i && i < size());
        assign(1, slot_[i], w);
    }

    T get(int i) const {
        assert(0 <= i && i < size());
        return read(1, slot_[i]).sum;
    }

    // [l,r) × [d,u) 内の有効な点に w ← a*w+b を適用する。
    void apply(Coord l, Coord d, Coord r, Coord u, T a, T b) {
        assert(l <= r && d <= u);
        if (l < r && d < u && size()) update(1, {l, d, r, u}, {a, b});
    }

    T sum(Coord l, Coord d, Coord r, Coord u) const {
        assert(l <= r && d <= u);
        if (l == r || d == u || !size()) return T{};
        return query(1, {l, d, r, u}).sum;
    }

    void dump() const {
#ifdef LOCAL
        for (int i = 0; i < size(); ++i) {
            const auto& p = items_[slot_[i]];
            std::cerr << i << ": (" << p.x << ',' << p.y << ") " << get(i) << '\n';
        }
#endif
    }

   private:
    using Ops = internal::lazy_ops::AffineSum<T>;
    // 小さな部分木は連続した点列のまま走査し、再帰と遅延伝播を減らす。
    static constexpr int bucket = 16;
    struct Item {
        Coord x, y;
        SumNode<T> val;
    };
    struct Box {
        Coord l, d, r, u;
        // 引数は部分木の外接矩形（右端・上端を含む）。自身は半開の検索範囲。
        bool outside(Box p) const { return p.r < l || r <= p.l || p.u < d || u <= p.d; }
        bool covers(Box p) const { return l <= p.l && p.r < r && d <= p.d && p.u < u; }
        bool contains(const Item& p) const { return l <= p.x && p.x < r && d <= p.y && p.y < u; }
        Box join(Box p) const { return {std::min(l, p.l), std::min(d, p.d), std::max(r, p.r), std::max(u, p.u)}; }
    };
    struct Node {
        Box box;
        int l, r;
        SumNode<T> val;
        Affine<T> lazy;
        bool small() const { return r - l <= bucket; }
        int child(int k, int pos) const { return 2 * k + (pos >= (l + r) / 2); }
    };
    std::vector<int> slot_;
    std::vector<Item> items_;
    std::vector<Node> nodes_;

    void pull(int k) { nodes_[k].val = Ops::op(nodes_[2 * k].val, nodes_[2 * k + 1].val); }

    void transform(int k, Affine<T> f) {
        auto& v = nodes_[k];
        v.val = Ops::mapping(f, v.val);
        v.lazy = Ops::composition(f, v.lazy);
    }

    void push(int k) {
        auto& v = nodes_[k];
        if (v.lazy.a == T(1) && v.lazy.b == T(0)) return;
        if (v.small()) {
            for (int i = v.l; i < v.r; ++i) items_[i].val = Ops::mapping(v.lazy, items_[i].val);
        } else {
            transform(2 * k, v.lazy);
            transform(2 * k + 1, v.lazy);
        }
        v.lazy = Ops::id();
    }

    void assign(int k, int target, T w) {
        // 過去の変換を先に伝播し、今追加した点には適用しない。
        auto& v = nodes_[k];
        push(k);
        if (v.small()) {
            items_[target].val = SumNode<T>(w);
            v.val = Ops::e();
            for (int i = v.l; i < v.r; ++i) v.val = Ops::op(v.val, items_[i].val);
            return;
        }
        assign(v.child(k, target), target, w);
        pull(k);
    }

    SumNode<T> read(int k, int target) const {
        const auto& v = nodes_[k];
        return Ops::mapping(v.lazy, v.small() ? items_[target].val : read(v.child(k, target), target));
    }

    void update(int k, const Box& q, Affine<T> f) {
        auto& v = nodes_[k];
        if (q.outside(v.box)) return;
        if (q.covers(v.box)) return transform(k, f);
        push(k);
        if (v.small()) {
            v.val = Ops::e();
            for (int i = v.l; i < v.r; ++i) {
                auto& p = items_[i];
                if (q.contains(p)) p.val = Ops::mapping(f, p.val);
                v.val = Ops::op(v.val, p.val);
            }
            return;
        }
        update(2 * k, q, f);
        update(2 * k + 1, q, f);
        pull(k);
    }

    SumNode<T> query(int k, const Box& q) const {
        const auto& v = nodes_[k];
        if (q.outside(v.box)) return Ops::e();
        if (q.covers(v.box)) return v.val;
        auto s = Ops::e();
        if (v.small()) {
            for (int i = v.l; i < v.r; ++i)
                if (q.contains(items_[i])) s = Ops::op(s, items_[i].val);
        } else {
            s = Ops::op(query(2 * k, q), query(2 * k + 1, q));
        }
        return Ops::mapping(v.lazy, s);
    }
};
