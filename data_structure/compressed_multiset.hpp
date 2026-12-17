#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

#include "fenwick_tree.hpp"

// 値ごとに個数をまとめて増減し、順位と上位・下位 k 個の和を求める多重集合。
// 候補値をすべて渡す（重複可、初期状態は空）。各個数は非負、総個数は long に収まること。
// 候補数 n、異なる値の数 m（int に収まる）として構築 O(n log(n+1))、空間 O(n)。
// size は O(1)、更新・照会は k や増減個数によらず O(log(m+2))。
struct CompressedMultiset {
    explicit CompressedMultiset(const std::vector<long>& values) : xs_(compress(values)), counts_(int(xs_.size())), sums_(int(xs_.size())) {}

    long size() const { return size_; }

    // 未登録の値なら 0。
    long count(long x) const {
        int i = index(x);
        return i == -1 ? 0 : counts_.get(i);
    }

    // 登録済みの x を delta 個追加する。削除は負の delta を渡す。
    void add(long x, long delta) {
        int i = index(x);
        assert(i != -1 && delta >= -counts_.get(i) && delta <= std::numeric_limits<long>::max() - size_);
        counts_.add(i, delta);
        sums_.add(i, __int128_t(x) * delta);
        size_ += delta;
    }

    // 小さい順に 0 始まりで k 番目の値。
    long kth(long k) const {
        assert(0 <= k && k < size_);
        return xs_[counts_.lower_bound(k + 1)];
    }

    // どちらの和も 0 <= k <= size()。0 個なら 0。
    __int128_t sum_smallest(long k) const {
        assert(0 <= k && k <= size_);
        if (k == 0) return 0;
        // k 個目と同じ値は、残りの個数だけ足す。負の値もあるため個数で境界を探す。
        int i = counts_.lower_bound(k);
        return sums_.sum(i) + __int128_t(xs_[i]) * (k - counts_.sum(i));
    }

    __int128_t sum_largest(long k) const {
        assert(0 <= k && k <= size_);
        return sums_.sum(sums_.size()) - sum_smallest(size_ - k);
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        bool first = true;
        for (int i = 0; i < int(xs_.size()); ++i) {
            long c = counts_.get(i);
            if (!c) continue;
            if (!first) std::cerr << ' ';
            std::cerr << xs_[i] << ':' << c;
            first = false;
        }
        std::cerr << "]\n";
#endif
    }

   private:
    std::vector<long> xs_;
    FenwickTree<long> counts_;
    FenwickTree<__int128_t> sums_;
    long size_ = 0;

    static std::vector<long> compress(std::vector<long> xs) {
        std::sort(xs.begin(), xs.end());
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
        return xs;
    }

    int index(long x) const {
        auto it = std::lower_bound(xs_.begin(), xs_.end(), x);
        return it == xs_.end() || *it != x ? -1 : int(it - xs_.begin());
    }
};
