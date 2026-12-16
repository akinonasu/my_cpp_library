#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

// 座標の大きな点集合の一点加算と矩形和。更新する全座標を構築時に渡す。重複可、初期値は 0。
// クエリの境界は未登録でもよい。空矩形と未登録点の get は T{}。途中の和・差は T に収まること。
// T{} を零元とする可換な加算を使う。演算・判定が O(1) のとき、入力点数 n に対し構築・空間 O(1 + n log(n+1))。
// add, set, sum, prefix_search は O(log²(n+2))、get は O(log(n+2))。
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
        for (int i = int(it - points_.begin()); i > 0; i &= i - 1) add_prefix_y(res, i - 1, y);
        return res;
    }

    // [x1, x2) × [y1, y2) の和。
    T sum(long x1, long y1, long x2, long y2) const {
        assert(x1 <= x2 && y1 <= y2);
        if (x1 == x2 || y1 == y2) return T{};
        return sum(x2, y2) - sum(x1, y2) - sum(x2, y1) + sum(x1, y1);
    }

    struct Boundary {
        bool found;
        std::pair<long, long> point;
        T prefix;
    };

    // y が [y1, y2) の登録点を (x, y) の辞書順に 1 点ずつ足す。重複座標は 1 点。
    // pred(T{}) は真で、累積和に対する判定は真から偽へ単調に変化すること。
    // 初めて偽になる点とその直前までの和を返す。最後まで真なら {false, {}, 総和}。
    template <class F>
    Boundary prefix_search(__int128_t y1, __int128_t y2, F pred) const {
        assert(y1 <= y2 && pred(T{}));
        if (y1 == y2) return {false, {}, T{}};
        int p = 0;
        T prefix{};
        for (int step = int(std::bit_floor(unsigned(size()))); step; step >>= 1) {
            if (step > size() - p) continue;
            // 外側の木のこの節点は、次の step 点 [p, p + step) をちょうど覆う。
            int i = p + step - 1;
            T lo{}, hi{}, next = prefix;
            add_prefix_y(lo, i, y1);
            add_prefix_y(hi, i, y2);
            next += hi - lo;
            if (pred(next)) {
                p += step;
                prefix = next;
            }
        }
        if (p == size()) return {false, {}, prefix};
        return {true, points_[p], prefix};
    }

    void dump() const {
#ifdef LOCAL
        for (int i = 0; i < size(); ++i) {
            auto [x, y] = points_[i];
            std::cerr << '(' << x << ',' << y << ')';
            if constexpr (requires { std::cerr << values_[i]; }) std::cerr << ' ' << values_[i];
            std::cerr << '\n';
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

    template <class Y>
    int lower_y(int i, Y y) const {
        return int(std::lower_bound(ys_[i].begin(), ys_[i].end(), y) - ys_[i].begin());
    }

    template <class Y>
    void add_prefix_y(T& res, int i, Y y) const {
        for (int j = lower_y(i, y); j > 0; j &= j - 1) res += bit_[i][j - 1];
    }
};
