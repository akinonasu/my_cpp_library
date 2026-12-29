#pragma once
#include <cassert>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <limits>
#include <set>
#include <vector>

// 多重集合の小さい方から k 個の和。KLargestSum は大きい方から数える。
// k >= 0。要素数 n が k 未満なら全要素の和、k = 0 なら 0。取得する和は long に収まること。
// 空の構築・sum・size・k は O(1)、配列からの構築 O(n log(n+2))、挿入・削除・置換 O(log(n+2))。
// set_k は O(1+移動個数 log(n+2))、空間 O(n)。初期値は long に収まる整数とする。
template <class Compare = std::less<long>>
struct KSmallestSum {
    explicit KSmallestSum(int k) : k_(k) { assert(k >= 0); }

    template <class T>
    KSmallestSum(int k, const std::vector<T>& a) : KSmallestSum(k) {
        for (long x : a) insert(x);
    }

    int size() const { return int(chosen_.size() + rest_.size()); }
    int k() const { return k_; }
    long sum() const {
        assert(std::numeric_limits<long>::min() <= sum_ && sum_ <= std::numeric_limits<long>::max());
        return long(sum_);
    }

    void set_k(int k) {
        assert(k >= 0);
        k_ = k;
        balance();
    }

    void insert(long x) {
        chosen_.insert(x);
        sum_ += x;
        balance();
    }

    // 1 個だけ削除する。存在しなければ false。
    bool erase(long x) {
        auto it = chosen_.find(x);
        if (it != chosen_.end()) {
            chosen_.erase(it);
            sum_ -= x;
            balance();
            return true;
        }
        it = rest_.find(x);
        if (it == rest_.end()) return false;
        rest_.erase(it);
        return true;
    }

    // old_value を 1 個だけ new_value に置き換える。存在しなければ変更せず false。
    bool replace(long old_value, long new_value) {
        if (!erase(old_value)) return false;
        insert(new_value);
        return true;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        int i = 0;
        for (const auto* part : {&chosen_, &rest_}) {
            for (long x : *part) {
                if (i++) std::cerr << ' ';
                std::cerr << x;
            }
        }
        std::cerr << "]\n";
#endif
    }

   private:
    int k_;
    __int128_t sum_ = 0;
    std::multiset<long, Compare> chosen_, rest_;

    void balance() {
        while (int(chosen_.size()) > k_) {
            auto it = std::prev(chosen_.end());
            sum_ -= *it;
            rest_.insert(chosen_.extract(it));
        }
        while (int(chosen_.size()) < k_ && !rest_.empty()) {
            auto it = rest_.begin();
            sum_ += *it;
            chosen_.insert(rest_.extract(it));
        }
    }
};

using KLargestSum = KSmallestSum<std::greater<long>>;
