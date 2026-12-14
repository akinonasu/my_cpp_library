#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

#include "../segtree/segtree.hpp"

// 一次元の点集合。距離が k 以下の点同士を結んだとき、x の連結成分の両端の座標と点数を返す。
// 候補座標をすべて渡す（重複可、異なる座標数は 2^30 未満）。初期状態は空。k は照会ごとに指定できる。
// 候補数 n として構築 O(n log(n+2))、size O(1)、更新・照会 O(log(n+2))、空間 O(n)。
struct GapComponents {
    struct Component {
        long left, right;
        int size;
    };

    explicit GapComponents(const std::vector<long>& coordinates) : xs_(compress(coordinates)), seg_(int(xs_.size())) {}

    int size() const { return seg_.all_prod().size; }

    bool contains(long x) const {
        int i = index(x);
        return i != -1 && seg_.get(i).size;
    }

    // 未登録の座標や集合が変わらない操作は false。
    bool insert(long x) {
        int i = index(x);
        if (i == -1 || seg_.get(i).size) return false;
        seg_.set(i, {x, x, 1, 0});
        return true;
    }

    bool erase(long x) {
        int i = index(x);
        if (i == -1 || !seg_.get(i).size) return false;
        seg_.set(i, {});
        return true;
    }

    // x は集合に含まれ、k >= 0。left, right はともに成分に含まれる点。
    Component component(long x, long k) const {
        int i = index(x);
        assert(i != -1 && seg_.get(i).size && k >= 0);
        // 隣接点の間隔がすべて k 以下なら連結。空の葉を飛ばして左右の境界を求める。
        auto connected = [&](const Node& a) { return a.max_gap <= static_cast<unsigned long>(k); };
        int l = seg_.min_left(i + 1, connected);
        int r = seg_.max_right(i, connected);
        Node a = seg_.prod(l, r);
        return {a.left, a.right, a.size};
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        bool first = true;
        for (int i = 0; i < int(xs_.size()); ++i) {
            if (!seg_.get(i).size) continue;
            if (!first) std::cerr << ' ';
            std::cerr << xs_[i];
            first = false;
        }
        std::cerr << "]\n";
#endif
    }

   private:
    struct Node {
        long left, right;
        int size;
        unsigned long max_gap;
    };

    static Node op(Node a, Node b) {
        if (!a.size) return b;
        if (!b.size) return a;
        auto gap = static_cast<unsigned long>(__int128_t(b.left) - a.right);
        return {a.left, b.right, a.size + b.size, std::max({a.max_gap, b.max_gap, gap})};
    }
    static Node e() { return {}; }

    std::vector<long> xs_;
    SegTree<Node, op, e> seg_;

    static std::vector<long> compress(std::vector<long> xs) {
        std::sort(xs.begin(), xs.end());
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
        return xs;
    }

    int index(long x) const {
        auto it = std::lower_bound(xs_.begin(), xs_.end(), x);
        return it != xs_.end() && *it == x ? int(it - xs_.begin()) : -1;
    }
};
