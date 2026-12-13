#pragma once
#include <cassert>
#include <iostream>
#include <vector>

// 2 次元の一点加算と矩形和。行・列の順で指定し、範囲は [r1, r2) × [c1, c2)。
// 各行は同じ長さとし、途中の和・差も T に収まること。空矩形は T{}。
// 構築・空間 O(h(w+1))、add, set, get, sum は O(log(h+2) log(w+2))。
template <class T = long>
struct FenwickTree2D {
    FenwickTree2D(int h, int w) : h_(h), w_(w) {
        assert(h >= 0 && w >= 0);
        data_.resize(h);
        for (auto& row : data_) row.resize(w);
    }

    explicit FenwickTree2D(const std::vector<std::vector<T>>& a)
        : h_(int(a.size())), w_(a.empty() ? 0 : int(a[0].size())), data_(a) {
        // 各行で構築してから、各列で構築する。
        for (auto& row : data_) {
            assert(int(row.size()) == w_);
            for (int j = 0; j < w_; ++j) {
                int p = j | (j + 1);
                if (p < w_) row[p] += row[j];
            }
        }
        for (int i = 0; i < h_; ++i) {
            int p = i | (i + 1);
            if (p < h_) {
                for (int j = 0; j < w_; ++j) data_[p][j] += data_[i][j];
            }
        }
    }

    int height() const { return h_; }
    int width() const { return w_; }

    void add(int r, int c, T x) {
        assert(0 <= r && r < h_ && 0 <= c && c < w_);
        for (int i = r; i < h_; i |= i + 1)
            for (int j = c; j < w_; j |= j + 1) data_[i][j] += x;
    }

    T sum(int r, int c) const {
        assert(0 <= r && r <= h_ && 0 <= c && c <= w_);
        T res{};
        for (int i = r; i > 0; i &= i - 1)
            for (int j = c; j > 0; j &= j - 1) res += data_[i - 1][j - 1];
        return res;
    }

    T sum(int r1, int c1, int r2, int c2) const {
        assert(0 <= r1 && r1 <= r2 && r2 <= h_ && 0 <= c1 && c1 <= c2 && c2 <= w_);
        if (r1 == r2 || c1 == c2) return T{};
        return sum(r2, c2) - sum(r1, c2) - sum(r2, c1) + sum(r1, c1);
    }

    T get(int r, int c) const { return sum(r, c, r + 1, c + 1); }
    void set(int r, int c, T x) { add(r, c, x - get(r, c)); }

    void dump() const {
#ifdef LOCAL
        for (int i = 0; i < h_; ++i) {
            std::cerr << '[';
            for (int j = 0; j < w_; ++j) {
                if (j) std::cerr << ' ';
                std::cerr << get(i, j);
            }
            std::cerr << "]\n";
        }
#endif
    }

   private:
    int h_, w_;
    std::vector<std::vector<T>> data_;
};
