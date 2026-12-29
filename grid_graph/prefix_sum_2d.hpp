#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "grid_base.hpp"

// 2 次元累積和・いもす法。(H+1)(W+1) は int、途中の和・差は T に収まること。
// 寸法で構築したら add → build → sum、または add_rect → build → get の順で使う。
// build は 1 回だけ。盤面・配列・関数からの構築時は実行済み。空矩形の和は 0。
// 構築・build は時間・空間 O((H+1)(W+1))、更新・取得は O(1)。
template <class T = long>
struct PrefixSum2D {
    PrefixSum2D() : PrefixSum2D(0, 0) {}

    // 事前条件: h >= 0, w >= 0
    PrefixSum2D(int h, int w) : h_(h), w_(w) {
        assert(h >= 0 && w >= 0 && (h + 1L) * (w + 1L) <= std::numeric_limits<int>::max());
        data_.assign((h + 1L) * (w + 1L), T(0));
    }

    // 行優先で各マスの value(r, c) を 1 回ずつ呼ぶ。中間の盤面は不要。
    template <class F>
    PrefixSum2D(int h, int w, F value) : PrefixSum2D(h, w) {
        for (int r = 0; r < h_; ++r)
            for (int c = 0; c < w_; ++c) add(r, c, T(value(r, c)));
        build();
    }

    template <class U>
    PrefixSum2D(const Grid<U>& g)
        : PrefixSum2D(g.h(), g.w(), [&](int r, int c) -> const U& { return g(r, c); }) {}

    // 指定した値と一致するマスの個数を数える。
    template <class U, class V>
    PrefixSum2D(const Grid<U>& g, const V& value)
        : PrefixSum2D(g.h(), g.w(), [&](int r, int c) { return g(r, c) == value; }) {}

    // 文字盤面の各行は同じ長さとする。
    PrefixSum2D(const std::vector<std::string>& rows, char ch)
        : PrefixSum2D(int(rows.size()), rows.empty() ? 0 : int(rows[0].size())) {
        for (int r = 0; r < h_; ++r) {
            assert(int(rows[r].size()) == w_);
            for (int c = 0; c < w_; ++c) add(r, c, T(rows[r][c] == ch));
        }
        build();
    }

    template <class U>
    PrefixSum2D(const std::vector<std::vector<U>>& v) : PrefixSum2D(int(v.size()), v.empty() ? 0 : int(v[0].size())) {
        for (int r = 0; r < h_; ++r) {
            assert(int(v[r].size()) == w_);
            for (int c = 0; c < w_; ++c)
                add(r, c, T(v[r][c]));
        }
        build();
    }

    int h() const { return h_; }
    int w() const { return w_; }

    // 1点加算（build() 前に呼ぶ）
    void add(int r, int c, const T& val) {
#ifdef LOCAL
        assert(!built_ && "update before build()");
#endif
        assert(in_grid(r, c, h_, w_));
        data_[(r + 1) * (w_ + 1) + (c + 1)] += val;
    }

    // 2次元いもす法用: 半開区間 [r1, r2) x [c1, c2) に val を一括加算（build() 前に呼ぶ）
    // 事前条件: 0 <= r1 <= r2 <= h_ && 0 <= c1 <= c2 <= w_
    void add_rect(int r1, int c1, int r2, int c2, const T& val) {
#ifdef LOCAL
        assert(!built_ && "update before build()");
#endif
        assert(0 <= r1 && r1 <= r2 && r2 <= h_);
        assert(0 <= c1 && c1 <= c2 && c2 <= w_);
        if (r1 == r2 || c1 == c2) return;
        add(r1, c1, val);
        if (r2 < h_) add(r2, c1, -val);
        if (c2 < w_) add(r1, c2, -val);
        if (r2 < h_ && c2 < w_) add(r2, c2, val);
    }

    void build() {
#ifdef LOCAL
        assert(!built_ && "build() already called");
#endif
        for (int r = 1; r <= h_; ++r) {
            for (int c = 1; c <= w_; ++c) {
                data_[r * (w_ + 1) + c] +=
                    data_[(r - 1) * (w_ + 1) + c] + data_[r * (w_ + 1) + (c - 1)] - data_[(r - 1) * (w_ + 1) + (c - 1)];
            }
        }
#ifdef LOCAL
        built_ = true;
#endif
    }

    // 累積和用: build() 後に半開区間 [r1, r2) x [c1, c2) の総和を取得
    // 事前条件: 0 <= r1 <= r2 <= h_ && 0 <= c1 <= c2 <= w_
    T sum(int r1, int c1, int r2, int c2) const {
#ifdef LOCAL
        assert(built_ && "query after build()");
#endif
        assert(0 <= r1 && r1 <= r2 && r2 <= h_);
        assert(0 <= c1 && c1 <= c2 && c2 <= w_);
        return data_[r2 * (w_ + 1) + c2] - data_[r1 * (w_ + 1) + c2] - data_[r2 * (w_ + 1) + c1] + data_[r1 * (w_ + 1) + c1];
    }

    // 盤面を上下左右に繰り返したときの [r1,r2) × [c1,c2) の和。負座標も可、空なら 0。
    // 点加算の build 後、H,W > 0、面積は unsigned long、答えは long に収まること。時間・追加空間 O(1)。
    long periodic_sum(long r1, long c1, long r2, long c2) const
        requires(std::signed_integral<T> && sizeof(T) <= sizeof(long))
    {
#ifdef LOCAL
        assert(built_ && "query after build()");
#endif
        assert(h_ > 0 && w_ > 0 && r1 <= r2 && c1 <= c2);
        auto height = static_cast<unsigned long>(__int128_t(r2) - r1);
        auto width = static_cast<unsigned long>(__int128_t(c2) - c1);
        assert(__uint128_t(height) * width <= std::numeric_limits<unsigned long>::max());
        if (height == 0 || width == 0) return 0;

        // 各軸を全周期と、開始位置から周期端をまたぐことのある端数に分ける。
        struct Part {
            int l, r;
            unsigned long copies;
        };
        auto split = [](long start, unsigned long length, int period) {
            int l = int(start % period);
            if (l < 0) l += period;
            int rem = int(length % period), first = std::min(rem, period - l);
            return std::array<Part, 3>{{{0, period, length / period}, {l, l + first, 1}, {0, rem - first, 1}}};
        };
        auto rows = split(r1, height, h_), cols = split(c1, width, w_);
        auto prefix = [&](int r, int c) -> __int128_t { return data_[r * (w_ + 1) + c]; };
        __int128_t ans = 0;
        for (auto [a, b, nr] : rows) {
            if (a == b || nr == 0) continue;
            for (auto [x, y, nc] : cols) {
                if (x == y || nc == 0) continue;
                auto sum = prefix(b, y) - prefix(a, y) - prefix(b, x) + prefix(a, x);
                ans += sum * nr * nc;
            }
        }
        assert(std::numeric_limits<long>::min() <= ans && ans <= std::numeric_limits<long>::max());
        return static_cast<long>(ans);
    }

    // いもす法用（または [0, r+1) x [0, c+1) の累積和）: build() 後のマス (r, c) の値を取得
    T get(int r, int c) const {
#ifdef LOCAL
        assert(built_ && "query after build()");
#endif
        assert(in_grid(r, c, h_, w_));
        return data_[(r + 1) * (w_ + 1) + (c + 1)];
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "PrefixSum2D(" << h_ << "x" << w_ << "):\n";
        if constexpr (requires(const T& x) { std::cerr << x; }) {
            for (int r = 0; r < h_; ++r) {
                for (int c = 0; c < w_; ++c) {
                    if (c > 0) std::cerr << ' ';
                    std::cerr << data_[(r + 1) * (w_ + 1) + (c + 1)];
                }
                std::cerr << '\n';
            }
        }
#endif
    }

   private:
    int h_, w_;
    std::vector<T> data_;
#ifdef LOCAL
    bool built_ = false;
#endif
};
