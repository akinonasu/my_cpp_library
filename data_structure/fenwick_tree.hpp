#pragma once
#include <bit>
#include <cassert>
#include <iostream>
#include <vector>

// 一点加算と半開区間の総和。T{} は加法単位元で、途中の和も T に収まること。
// サイズまたは配列からの構築・空間 O(n)、更新・区間和・境界探索は O(log(n+1))。
// sum(r) は [0, r)、sum(l, r) は [l, r) の和。空区間の和は T{}。
template <class T = long>
struct FenwickTree {
    FenwickTree() = default;
    explicit FenwickTree(int n) {
        assert(n >= 0);
        data_.resize(n);
    }

    explicit FenwickTree(const std::vector<T>& a) : data_(a) {
        for (int i = 0; i < size(); ++i) {
            int parent = i | (i + 1);
            if (parent < size()) data_[parent] += data_[i];
        }
    }

    int size() const { return int(data_.size()); }

    void add(int i, T x) {
        assert(0 <= i && i < size());
        for (; i < size(); i |= i + 1) data_[i] += x;
    }

    T sum(int r) const {
        assert(0 <= r && r <= size());
        T res{};
        for (; r > 0; r &= r - 1) res += data_[r - 1];
        return res;
    }

    T sum(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        return sum(r) - sum(l);
    }

    T get(int i) const {
        assert(0 <= i && i < size());
        return sum(i, i + 1);
    }

    void set(int i, T x) { add(i, x - get(i)); }

    // 全要素が非負のとき、sum(i + 1) >= x となる最小の添字 i。存在しなければ -1。
    int lower_bound(T x) const {
        int i = 0;
        for (int step = int(std::bit_floor(unsigned(size()))); step; step >>= 1) {
            if (step <= size() - i && data_[i + step - 1] < x) {
                i += step;
                x -= data_[i - 1];
            }
        }
        return i == size() ? -1 : i;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < size(); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << get(i);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    std::vector<T> data_;
};
