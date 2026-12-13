#pragma once
#include <algorithm>
#include <cassert>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>
#include "neighbors.hpp"

// 1 次元配列ベースの長方形グリッド。構築・変形は時間・空間 O(HW)。
// 1 マスの参照・更新、座標変換、近傍列挙は O(1)。fill, find, find_all は時間 O(HW)。
// 注意: std::vector<bool> 回避のため bool グリッドには char / int を使用すること
template <class T>
struct Grid {
    Grid() : h_(0), w_(0) {}

    // 事前条件: h >= 0, w >= 0
    Grid(int h, int w, const T& init = T()) : h_(h), w_(w) {
        assert(h >= 0 && w >= 0 && long(h) * w <= std::numeric_limits<int>::max());
        data_ = std::vector<T>(long(h) * w, init);
    }

    // 事前条件: 全行のサイズが一致すること
    Grid(const std::vector<std::vector<T>>& v) : h_(int(v.size())), w_(h_ == 0 ? 0 : int(v[0].size())) {
        assert(long(h_) * w_ <= std::numeric_limits<int>::max());
        data_.reserve(long(h_) * w_);
        for (int r = 0; r < h_; ++r) {
            assert(int(v[r].size()) == w_);
            for (int c = 0; c < w_; ++c)
                data_.push_back(v[r][c]);
        }
    }

    // 事前条件: 全行の長さが一致すること
    Grid(const std::vector<std::string>& s) : h_(int(s.size())), w_(h_ == 0 ? 0 : int(s[0].size())) {
        assert(long(h_) * w_ <= std::numeric_limits<int>::max());
        data_.reserve(long(h_) * w_);
        for (int r = 0; r < h_; ++r) {
            assert(int(s[r].size()) == w_);
            for (int c = 0; c < w_; ++c)
                data_.push_back(T(s[r][c]));
        }
    }

    // Grid g{"S#G", "..."} のように文字列を行ごとに渡す。{h, w} と区別する。
    template <class Row>
        requires std::is_convertible_v<Row, std::string_view>
    Grid(std::initializer_list<Row> rows) : Grid(std::vector<std::string>(rows.begin(), rows.end())) {}

    int h() const { return h_; }
    int w() const { return w_; }
    int size() const { return h_ * w_; }
    bool empty() const { return data_.empty(); }

    bool in(int r, int c) const { return in_grid(r, c, h_, w_); }
    bool in(GridPos p) const { return in(p.first, p.second); }

    int id(int r, int c) const {
        assert(in(r, c));
        return r * w_ + c;
    }

    int id(GridPos p) const { return id(p.first, p.second); }

    GridPos pos(int idx) const {
        assert(0 <= idx && idx < h_ * w_);
        return {idx / w_, idx % w_};
    }

    T& operator()(int r, int c) {
        assert(in(r, c));
        return data_[r * w_ + c];
    }
    const T& operator()(int r, int c) const {
        assert(in(r, c));
        return data_[r * w_ + c];
    }

    T& operator[](int r, int c) {
        assert(in(r, c));
        return data_[r * w_ + c];
    }
    const T& operator[](int r, int c) const {
        assert(in(r, c));
        return data_[r * w_ + c];
    }

    T& operator[](GridPos p) { return data_[id(p)]; }
    const T& operator[](GridPos p) const { return data_[id(p)]; }

    std::span<T> operator[](int r) {
        assert(0 <= r && r < h_);
        return std::span<T>(data_.data() + r * w_, w_);
    }
    std::span<const T> operator[](int r) const {
        assert(0 <= r && r < h_);
        return std::span<const T>(data_.data() + r * w_, w_);
    }

    T get_or(int r, int c, const T& def) const { return in(r, c) ? data_[r * w_ + c] : def; }

    void fill(const T& val) { std::fill(data_.begin(), data_.end(), val); }

    // 行優先で最初の座標（なければ {-1, -1}）、または全座標を返す。追加空間は出力分のみ。
    GridPos find(const T& val) const {
        for (int i = 0; i < size(); ++i)
            if (data_[i] == val) return pos(i);
        return {-1, -1};
    }

    std::vector<GridPos> find_all(const T& val) const {
        std::vector<GridPos> res;
        for (int i = 0; i < size(); ++i)
            if (data_[i] == val) res.push_back(pos(i));
        return res;
    }

    internal::NeighborList<4> adj4(int r, int c) const { return ::adj4(r, c, h_, w_); }
    internal::NeighborList<8> adj8(int r, int c) const { return ::adj8(r, c, h_, w_); }

    template <int D = 4>
    auto adj(GridPos p) const {
        static_assert(D == 4 || D == 8);
        if constexpr (D == 4) return adj4(p.first, p.second);
        else return adj8(p.first, p.second);
    }

    Grid rotate_cw() const {
        Grid res(w_, h_);
        for (int r = 0; r < h_; ++r) {
            for (int c = 0; c < w_; ++c) {
                res(c, h_ - 1 - r) = (*this)(r, c);
            }
        }
        return res;
    }

    Grid rotate_ccw() const {
        Grid res(w_, h_);
        for (int r = 0; r < h_; ++r) {
            for (int c = 0; c < w_; ++c) {
                res(w_ - 1 - c, r) = (*this)(r, c);
            }
        }
        return res;
    }

    Grid rotate_180() const {
        Grid res(h_, w_);
        for (int r = 0; r < h_; ++r) {
            for (int c = 0; c < w_; ++c) {
                res(h_ - 1 - r, w_ - 1 - c) = (*this)(r, c);
            }
        }
        return res;
    }

    Grid flip_v() const {
        Grid res(h_, w_);
        for (int r = 0; r < h_; ++r) {
            for (int c = 0; c < w_; ++c) {
                res(h_ - 1 - r, c) = (*this)(r, c);
            }
        }
        return res;
    }

    Grid flip_h() const {
        Grid res(h_, w_);
        for (int r = 0; r < h_; ++r) {
            for (int c = 0; c < w_; ++c) {
                res(r, w_ - 1 - c) = (*this)(r, c);
            }
        }
        return res;
    }

    Grid transpose() const {
        Grid res(w_, h_);
        for (int r = 0; r < h_; ++r) {
            for (int c = 0; c < w_; ++c) {
                res(c, r) = (*this)(r, c);
            }
        }
        return res;
    }

    // 半開区間 [r1, r2) x [c1, c2) の切り出し
    // 事前条件: 0 <= r1 <= r2 <= h_ && 0 <= c1 <= c2 <= w_
    Grid subgrid(int r1, int c1, int r2, int c2) const {
        assert(0 <= r1 && r1 <= r2 && r2 <= h_);
        assert(0 <= c1 && c1 <= c2 && c2 <= w_);
        Grid res(r2 - r1, c2 - c1);
        for (int r = r1; r < r2; ++r) {
            for (int c = c1; c < c2; ++c) {
                res(r - r1, c - c1) = (*this)(r, c);
            }
        }
        return res;
    }

    // 上下左右に幅 pad の番兵 val を付加した (h + 2*pad) x (w + 2*pad) グリッドを生成
    // 事前条件: pad >= 0
    Grid padded(int pad, const T& val) const {
        assert(pad >= 0);
        Grid res(h_ + 2 * pad, w_ + 2 * pad, val);
        for (int r = 0; r < h_; ++r) {
            for (int c = 0; c < w_; ++c) {
                res(r + pad, c + pad) = (*this)(r, c);
            }
        }
        return res;
    }

    bool operator==(const Grid& rhs) const = default;

    void dump() const {
#ifdef LOCAL
        std::cerr << "Grid(" << h_ << "x" << w_ << "):\n";
        for (int r = 0; r < h_; ++r) {
            for (int c = 0; c < w_; ++c) {
                if constexpr (std::is_same_v<T, char>) {
                    std::cerr << data_[r * w_ + c];
                } else {
                    if (c > 0) std::cerr << ' ';
                    std::cerr << data_[r * w_ + c];
                }
            }
            std::cerr << '\n';
        }
#endif
    }

   private:
    int h_, w_;
    std::vector<T> data_;
};

Grid(const std::vector<std::string>&) -> Grid<char>;
template <class Row>
    requires std::is_convertible_v<Row, std::string_view>
Grid(std::initializer_list<Row>) -> Grid<char>;
