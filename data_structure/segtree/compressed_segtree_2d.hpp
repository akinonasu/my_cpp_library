#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

// 疎な点集合の一点代入と矩形積。set する座標をすべて渡す。重複は 1 点とし、初期値は e()。
// op は結合的・可換で単位元が e()。空矩形・未登録点の get は e()。矩形の端点は未登録でもよい。
// 入力点数 n < 2^30、演算・コピーが O(1) のとき構築・空間 O(1 + n log(n+1))。
// set・prod は O(log²(n+2))、get は O(log(n+2))、size（異なる点数）・all_prod は O(1)。
template <class S, auto op, auto e>
struct CompressedSegTree2D {
    explicit CompressedSegTree2D(const std::vector<std::pair<long, long>>& points) : points_(points) {
        assert(points.size() < (1U << 30));
        std::sort(points_.begin(), points_.end());
        points_.erase(std::unique(points_.begin(), points_.end()), points_.end());
        int n = size();
        std::vector<int> order(n);
        std::iota(order.begin(), order.end(), 0);
        std::sort(order.begin(), order.end(), [&](int a, int b) { return points_[a].second < points_[b].second; });

        // 外の木は x 順。内の木では同じ y の点にも別々の順位を与え、代入時に別の点を上書きしない。
        rank_.resize(n);
        ys_.resize(n);
        rows_.resize(2 * n);
        data_.resize(2 * n);
        for (int r = 0; r < n; ++r) {
            int p = order[r];
            rank_[p] = r;
            ys_[r] = points_[p].second;
            for (int i = p + n; i; i >>= 1) rows_[i].push_back(r);
        }
        for (int i = 1; i < 2 * n; ++i) data_[i].assign(2 * rows_[i].size(), e());
    }

    int size() const { return int(points_.size()); }

    void set(long x, long y, S value) {
        int p = index(x, y);
        assert(p != -1);
        for (int i = p + size(); i; i >>= 1) {
            int j = leaf(i, rank_[p]);
            data_[i][j] = value;
            for (j >>= 1; j; j >>= 1) data_[i][j] = op(data_[i][2 * j], data_[i][2 * j + 1]);
        }
    }

    S get(long x, long y) const {
        int p = index(x, y);
        return p == -1 ? e() : data_[p + size()][1];
    }

    // [x1, x2) × [y1, y2)。long の最大値の 1 つ先も指定できる。
    S prod(__int128_t x1, __int128_t y1, __int128_t x2, __int128_t y2) const {
        assert(x1 <= x2 && y1 <= y2);
        int a = lower_y(y1), b = lower_y(y2);
        if (a == b) return e();
        S res = e();
        auto fold_row = [&](int i) {
            for (int l = leaf(i, a), r = leaf(i, b); l < r; l >>= 1, r >>= 1) {
                if (l & 1) res = op(res, data_[i][l++]);
                if (r & 1) res = op(res, data_[i][--r]);
            }
        };
        for (int l = lower_x(x1) + size(), r = lower_x(x2) + size(); l < r; l >>= 1, r >>= 1) {
            if (l & 1) fold_row(l++);
            if (r & 1) fold_row(--r);
        }
        return res;
    }

    S all_prod() const { return size() == 0 ? e() : data_[1][1]; }

    void dump() const {
#ifdef LOCAL
        for (int p = 0; p < size(); ++p) {
            auto [x, y] = points_[p];
            if (!p || points_[p - 1].first != x)
                std::cerr << x << ": [";
            else
                std::cerr << ' ';
            std::cerr << y << ':' << data_[p + size()][1];
            if (p + 1 == size() || points_[p + 1].first != x) std::cerr << "]\n";
        }
#endif
    }

   private:
    std::vector<std::pair<long, long>> points_;
    std::vector<int> rank_;
    std::vector<long> ys_;
    std::vector<std::vector<int>> rows_;
    std::vector<std::vector<S>> data_;

    int index(long x, long y) const {
        std::pair p{x, y};
        auto it = std::lower_bound(points_.begin(), points_.end(), p);
        return it == points_.end() || *it != p ? -1 : int(it - points_.begin());
    }

    int lower_x(__int128_t x) const {
        auto it = std::lower_bound(points_.begin(), points_.end(), x, [](const auto& p, __int128_t v) { return p.first < v; });
        return int(it - points_.begin());
    }

    int lower_y(__int128_t y) const {
        return int(std::lower_bound(ys_.begin(), ys_.end(), y) - ys_.begin());
    }

    int leaf(int i, int rank) const {
        const auto& row = rows_[i];
        return int(row.size()) + int(std::lower_bound(row.begin(), row.end(), rank) - row.begin());
    }
};
