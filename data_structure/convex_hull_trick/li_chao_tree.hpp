#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

// 直線・線分の追加と一点での最小値。問い合わせる x 座標を構築時にすべて渡す。重複・空も可。
// n 個の入力に対し構築 O(n log(n+1))、空間 O(n)。直線追加・問い合わせは O(log(n+2))、
// 線分追加は O(log²(n+2))。比較は 128 bit で行い、取得する最小値は long に収まること。
struct LiChaoTree {
    explicit LiChaoTree(const std::vector<long>& xs) : xs_(xs) {
        std::sort(xs_.begin(), xs_.end());
        xs_.erase(std::unique(xs_.begin(), xs_.end()), xs_.end());
        assert(size() < (1 << 30));
        tree_.resize(4L * size());
    }

    // 登録した異なる座標の数。
    int size() const { return int(xs_.size()); }

    // y = ax + b を全体に追加する。
    void add_line(long a, long b) {
        if (size()) insert(1, 0, size(), {a, b, true});
    }

    // y = ax + b を l <= x < r に追加する。端点の登録は不要。
    void add_segment(long l, long r, long a, long b) {
        assert(l <= r);
        int left = index(l), right = index(r);
        if (left < right) add(1, 0, size(), left, right, {a, b, true});
    }

    // {存在するか, 最小値}。未登録の座標または有効な直線がない場合は {false, 0}。
    std::pair<bool, long> query(long x) const {
        int pos = index(x);
        if (pos == size() || xs_[pos] != x) return {false, 0};
        int k = 1, l = 0, r = size();
        bool found = false;
        __int128_t best = 0;
        while (true) {
            const auto& line = tree_[k];
            if (line.valid && (!found || line.eval(x) < best)) {
                found = true;
                best = line.eval(x);
            }
            if (r - l == 1) break;
            int m = (l + r) / 2;
            if (pos < m) {
                k = 2 * k;
                r = m;
            } else {
                k = 2 * k + 1;
                l = m;
            }
        }
        assert(std::numeric_limits<long>::min() <= best && best <= std::numeric_limits<long>::max());
        return {found, long(best)};
    }

    void dump() const {
#ifdef LOCAL
        for (long x : xs_) {
            auto [ok, y] = query(x);
            std::cerr << x << ' ';
            if (ok) std::cerr << y;
            else std::cerr << "INF";
            std::cerr << '\n';
        }
#endif
    }

   private:
    struct Line {
        long a = 0, b = 0;
        bool valid = false;
        __int128_t eval(long x) const { return __int128_t(a) * x + b; }
    };
    std::vector<long> xs_;
    std::vector<Line> tree_;

    int index(long x) const { return int(std::lower_bound(xs_.begin(), xs_.end(), x) - xs_.begin()); }

    void insert(int k, int l, int r, Line line) {
        auto& cur = tree_[k];
        if (!cur.valid) {
            cur = line;
            return;
        }
        // 中央で小さい直線を残す。もう一方が勝てるのは高々片側だけ。
        int m = (l + r) / 2;
        if (line.eval(xs_[m]) < cur.eval(xs_[m])) std::swap(line, cur);
        if (line.eval(xs_[l]) < cur.eval(xs_[l])) insert(2 * k, l, m, line);
        else if (line.eval(xs_[r - 1]) < cur.eval(xs_[r - 1])) insert(2 * k + 1, m, r, line);
    }

    void add(int k, int l, int r, int left, int right, Line line) {
        if (right <= l || r <= left) return;
        if (left <= l && r <= right) return insert(k, l, r, line);
        int m = (l + r) / 2;
        add(2 * k, l, m, left, right, line);
        add(2 * k + 1, m, r, left, right, line);
    }
};
