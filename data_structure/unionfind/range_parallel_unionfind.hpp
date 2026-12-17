#pragma once
#include <bit>
#include <cassert>
#include <functional>
#include <vector>
#include "unionfind.hpp"

// [0,n) 上で同じ長さの 2 区間の対応する頂点をまとめて併合する。併合の途中にも連結性を問い合わせられる。
// 構築・空間 O(n log(n+1))。区間併合 q 回で合計 O((n log(n+1) + q) α(n))（通知の処理を除く）。
// leader, same, size は償却 O(α(n))、count は O(1)、groups は O(n α(n))。
struct RangeParallelUnionFind {
    explicit RangeParallelUnionFind(int n = 0) : n_(n) {
        assert(n >= 0);
        levels_.emplace_back(n);
        for (long len = 2; len <= n; len *= 2) levels_.emplace_back(n - int(len) + 1);
    }

    // [a,a+len) と [b,b+len) の対応位置を併合し、減った連結成分数を返す。区間は重複可、空なら 0。
    int merge(int a, int b, int len) {
        return merge_with(a, b, len, [](int, int) {});
    }

    // 頂点の併合に成功するたび、直後に f(残る根, 吸収された根) を呼ぶ。f からの再併合は不可。
    template <class F>
    int merge_with(int a, int b, int len, F f) {
        assert(0 <= len && len <= n_);
        assert(0 <= a && a <= n_ - len && 0 <= b && b <= n_ - len);
        if (len == 0 || a == b) return 0;
        int before = count();
        // 両端から最大の 2 冪長の区間を取る。中央の重複部分では同じ頂点対が再び併合されるだけ。
        int h = std::bit_width(unsigned(len)) - 1;
        int shift = len - (1 << h);
        merge_blocks(h, a, b, f);
        if (shift > 0) merge_blocks(h, a + shift, b + shift, f);
        return before - count();
    }

    int leader(int v) { return levels_[0].leader(v); }
    bool same(int a, int b) { return levels_[0].same(a, b); }
    int size(int v) { return levels_[0].size(v); }
    int count() const { return levels_[0].count(); }
    std::vector<std::vector<int>> groups() { return levels_[0].groups(); }

    void dump() const {
#ifdef LOCAL
        levels_[0].dump();
#endif
    }

   private:
    int n_;
    std::vector<UnionFind> levels_;

    // h 段目は長さ 2^h の区間を左端で管理。同じ成分なら両半分もすでに併合済み。
    template <class F>
    void merge_blocks(int h, int a, int b, F& f) {
        if (h == 0) {
            levels_[0].merge_with(a, b, std::ref(f));
            return;
        }
        if (!levels_[h].merge(a, b)) return;
        int half = 1 << (h - 1);
        merge_blocks(h - 1, a, b, f);
        merge_blocks(h - 1, a + half, b + half, f);
    }
};
