#pragma once

#include <bit>
#include <cassert>
#include <iostream>
#include <iterator>
#include <map>
#include <utility>
#include <vector>

#include "segtree.hpp"

// 相異なる int キーと値の組を区間ソートし、現在の並び順で値の積を求める。
// n < 2^30。set 後もキーは列内で一意とする。op と e はモノイド（非可換でも可）。
// sort(l, r) は昇順、sort(l, r, true) は降順。区間は [l, r)、空積は e()。
// B = 32 とし op と e が定数時間なら、構築・空間 O(n+1)、all_prod は O(1)。
// get, prod, set は O(B+log(n+2))。sort は初期の n 個の併合分も含め、
// 構築後の q 操作合計で O((n+q)(B+log(n+2)))（償却、単発のソートは重くなり得る）。
template <class S, auto op, auto e>
struct SortableSegTree {
    explicit SortableSegTree(const std::vector<std::pair<int, S>>& a) : n_(int(a.size())) {
        assert(0 <= n_ && n_ < (1 << 30));
        // 葉が n 個の二分木の森なので、分岐用の領域も n 個あれば足りる。
        nodes_.assign(2 * n_, Node{0, 0, 1, -1, -1, e(), e()});
        free_.reserve(n_);
        std::vector<S> values;
        values.reserve(n_);
        for (int i = 0; i < n_; ++i) {
            const auto& [key, value] = a[i];
            nodes_[i] = {key, 0, 1, -1, -1, value, value};
            free_.push_back(n_ + i);
            runs_.emplace_hint(runs_.end(), i, Run{i, false});
            values.push_back(value);
        }
        seg_ = SegTree<S, op, e>(values);
    }

    int size() const { return n_; }

    void set(int i, int key, S value) {
        assert(0 <= i && i < n_);
        auto it = cut(i);
        cut(i + 1);
        nodes_[it->second.root] = {key, 0, 1, -1, -1, value, value};
        seg_.set(i, value);
    }

    std::pair<int, S> get(int i) const {
        assert(0 <= i && i < n_);
        auto [start, run] = *std::prev(runs_.upper_bound(i));
        int t = run.root, k = i - start;
        if (run.desc) k = nodes_[t].size - 1 - k;
        while (nodes_[t].size > 1) {
            int m = nodes_[nodes_[t].left].size;
            if (k < m) {
                t = nodes_[t].left;
            } else {
                k -= m;
                t = nodes_[t].right;
            }
        }
        return {nodes_[t].key, nodes_[t].asc};
    }

    void sort(int l, int r, bool descending = false) {
        assert(0 <= l && l <= r && r <= n_);
        if (r - l <= 1) return;
        auto first = cut(l), last = cut(r);
        Run& run = first->second;
        for (auto it = std::next(first); it != last;) {
            run.root = meld(run.root, it->second.root);
            seg_.set(it->first, e());
            it = runs_.erase(it);
        }
        run.desc = descending;
        seg_.set(l, product(run));
    }

    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= n_);
        if (l == r) return e();
        auto a = std::prev(runs_.upper_bound(l)), b = std::prev(runs_.lower_bound(r));
        if (a == b) return part(a->second, l - a->first, r - a->first);
        S left = part(a->second, l - a->first, nodes_[a->second.root].size);
        S middle = seg_.prod(std::next(a)->first, b->first);
        S right = part(b->second, 0, r - b->first);
        return op(op(left, middle), right);
    }

    S all_prod() const { return seg_.all_prod(); }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < n_; ++i) {
            if (i > 0) std::cerr << ' ';
            auto [key, value] = get(i);
            std::cerr << '(' << key << ',' << value << ')';
        }
        std::cerr << "]\n";
#endif
    }

   private:
    // 各整列済み区間を圧縮二分トライで持つ。key は最小キー、bit は分岐ビットの位置 + 1。
    // 符号ビットで分岐するときも小さいキー（負数）が左。葉以外は必ず両方の子を持つ。
    struct Node {
        int key, bit, size, left, right;
        S asc, desc;
    };
    struct Run {
        int root;
        bool desc;
    };
    int n_;
    std::vector<Node> nodes_;
    std::vector<int> free_;
    std::map<int, Run> runs_;
    SegTree<S, op, e> seg_; // 各区間の先頭にその積、それ以外には単位元を置く。

    S product(Run run) const { return run.desc ? nodes_[run.root].desc : nodes_[run.root].asc; }

    S part(Run run, int l, int r) const {
        const Node& x = nodes_[run.root];
        if (l == 0 && r == x.size) return product(run);
        Run a{run.desc ? x.right : x.left, run.desc}, b{run.desc ? x.left : x.right, run.desc};
        int m = nodes_[a.root].size;
        if (r <= m) return part(a, l, r);
        if (m <= l) return part(b, l - m, r - m);
        return op(part(a, l, m), part(b, 0, r - m));
    }

    void pull(int t) {
        Node& x = nodes_[t];
        const Node& a = nodes_[x.left];
        const Node& b = nodes_[x.right];
        x.key = a.key;
        x.size = a.size + b.size;
        x.asc = op(a.asc, b.asc);
        x.desc = op(b.desc, a.desc);
    }

    // 異なる上位ビット列なら一つの分岐を作る。同じなら重なる部分だけをたどる。
    // 圧縮前のトライを考えると、重なる各節点は併合で一つ減り、分割では高々 B 個増える。
    int meld(int a, int b) {
        if (nodes_[a].bit < nodes_[b].bit) std::swap(a, b);
        int bit = nodes_[a].bit;
        int diff = std::bit_width(unsigned(nodes_[a].key) ^ unsigned(nodes_[b].key));
        if (diff > bit) {
            if (nodes_[a].key > nodes_[b].key) std::swap(a, b);
            int t = free_.back();
            free_.pop_back();
            nodes_[t].bit = diff;
            nodes_[t].left = a;
            nodes_[t].right = b;
            pull(t);
            return t;
        }
        if (bit == nodes_[b].bit) {
            assert(bit > 0);
            int left = nodes_[b].left, right = nodes_[b].right;
            free_.push_back(b);
            nodes_[a].left = meld(nodes_[a].left, left);
            nodes_[a].right = meld(nodes_[a].right, right);
        } else if (diff == bit) {
            nodes_[a].right = meld(nodes_[a].right, b);
        } else {
            nodes_[a].left = meld(nodes_[a].left, b);
        }
        pull(a);
        return a;
    }

    // キーの小さい方から k 個を切り離す。両側が空でないので分岐が一つ不要になる。
    std::pair<int, int> split(int t, int k) {
        Node& x = nodes_[t];
        int m = nodes_[x.left].size;
        if (k == m) {
            free_.push_back(t);
            return {x.left, x.right};
        }
        if (k < m) {
            auto [a, b] = split(x.left, k);
            x.left = b;
            pull(t);
            return {a, t};
        }
        auto [a, b] = split(x.right, k - m);
        x.right = a;
        pull(t);
        return {t, b};
    }

    // 添字 i を整列済み区間の先頭にする。降順なら大きい方が前半。
    auto cut(int i) {
        if (i == n_) return runs_.end();
        auto it = std::prev(runs_.upper_bound(i));
        if (i == it->first) return it;
        Run& run = it->second;
        int k = i - it->first;
        auto [a, b] = split(run.root, run.desc ? nodes_[run.root].size - k : k);
        if (run.desc) std::swap(a, b);
        run.root = a;
        Run tail{b, run.desc};
        seg_.set(it->first, product(run));
        seg_.set(i, product(tail));
        return runs_.emplace_hint(std::next(it), i, tail);
    }
};
