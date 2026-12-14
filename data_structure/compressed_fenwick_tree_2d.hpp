#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

// 座標の大きな点集合の一点加算と矩形和。更新する全座標を構築時に渡す。重複可、初期値は 0。
// クエリの境界は未登録でもよい。空矩形と未登録点の get は T{}。途中の和・差は T に収まること。
// 入力点数 n に対し構築・空間 O(n log(n+1))、add, set, sum は O(log²(n+2))、get は O(log(n+2))。
template <class T = long>
struct CompressedFenwickTree2D {
    explicit CompressedFenwickTree2D(const std::vector<std::pair<long, long>>& points) : points_(points) {
        std::sort(points_.begin(), points_.end());
        points_.erase(std::unique(points_.begin(), points_.end()), points_.end());
        int n = size();
        ys_.resize(n);
        bit_.resize(n);
        values_.resize(n);
        // y の昇順に追加すると、各節点でソートし直さずに済む。
        std::vector<int> order(n);
        std::iota(order.begin(), order.end(), 0);
        std::sort(order.begin(), order.end(), [&](int i, int j) { return points_[i].second < points_[j].second; });
        for (int p : order) {
            long y = points_[p].second;
            for (int i = p; i < n; i |= i + 1) {
                if (ys_[i].empty() || ys_[i].back() != y) ys_[i].push_back(y);
            }
        }
        for (int i = 0; i < n; ++i) bit_[i].resize(ys_[i].size());
    }

    int size() const { return int(points_.size()); }

    void add(long x, long y, T value) {
        int p = index(x, y);
        assert(p != -1);
        values_[p] += value;
        for (int i = p; i < size(); i |= i + 1) {
            int m = int(ys_[i].size());
            for (int j = lower_y(i, y); j < m; j |= j + 1) bit_[i][j] += value;
        }
    }

    T get(long x, long y) const {
        int p = index(x, y);
        return p == -1 ? T{} : values_[p];
    }

    void set(long x, long y, T value) { add(x, y, value - get(x, y)); }

    // 第 1 座標が x 未満かつ第 2 座標が y 未満の点の和。
    T sum(long x, long y) const {
        auto it = std::lower_bound(points_.begin(), points_.end(), x,
                                   [](const auto& p, long v) { return p.first < v; });
        T res{};
        for (int i = int(it - points_.begin()); i > 0; i &= i - 1)
            for (int j = lower_y(i - 1, y); j > 0; j &= j - 1) res += bit_[i - 1][j - 1];
        return res;
    }

    // [x1, x2) × [y1, y2) の和。
    T sum(long x1, long y1, long x2, long y2) const {
        assert(x1 <= x2 && y1 <= y2);
        if (x1 == x2 || y1 == y2) return T{};
        return sum(x2, y2) - sum(x1, y2) - sum(x2, y1) + sum(x1, y1);
    }

    void dump() const {
#ifdef LOCAL
        for (int i = 0; i < size(); ++i) {
            auto [x, y] = points_[i];
            std::cerr << '(' << x << ',' << y << ") " << values_[i] << '\n';
        }
#endif
    }

   private:
    std::vector<std::pair<long, long>> points_;
    std::vector<std::vector<long>> ys_;
    std::vector<std::vector<T>> bit_;
    std::vector<T> values_;

    int index(long x, long y) const {
        std::pair p{x, y};
        auto it = std::lower_bound(points_.begin(), points_.end(), p);
        return it == points_.end() || *it != p ? -1 : int(it - points_.begin());
    }

    int lower_y(int i, long y) const {
        return int(std::lower_bound(ys_[i].begin(), ys_[i].end(), y) - ys_[i].begin());
    }
};
