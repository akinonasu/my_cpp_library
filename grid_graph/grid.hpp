#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <deque>
#include <iostream>
#include <queue>
#include <span>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// 方向定数: 0:U, 1:R, 2:D, 3:L (時計回り)
inline constexpr std::array<int, 4> dr4 = {-1, 0, 1, 0};
inline constexpr std::array<int, 4> dc4 = {0, 1, 0, -1};
inline constexpr std::array<int, 4> dr_diag = {-1, -1, 1, 1};
inline constexpr std::array<int, 4> dc_diag = {-1, 1, 1, -1};
inline constexpr std::array<int, 8> dr8 = {-1, -1, 0, 1, 1, 1, 0, -1};
inline constexpr std::array<int, 8> dc8 = {0, 1, 1, 1, 0, -1, -1, -1};
inline constexpr std::array<char, 4> dir_chars = {'U', 'R', 'D', 'L'};

// 方向文字 ('U'/'R'/'D'/'L', '^'/'>'/'v'/'<', 'N'/'E'/'S'/'W') -> [0, 4), 不正なら -1
// 時間: O(1), 空間: O(1)
inline int dir_index(char c) {
    switch (c) {
        case 'U':
        case 'u':
        case '^':
        case 'N':
            return 0;
        case 'R':
        case 'r':
        case '>':
        case 'E':
            return 1;
        case 'D':
        case 'd':
        case 'v':
        case 'S':
            return 2;
        case 'L':
        case 'l':
        case '<':
        case 'W':
            return 3;
        default:
            return -1;
    }
}

// 範囲内判定: 0 <= r < h && 0 <= c < w
// 時間: O(1), 空間: O(1)
inline bool in_grid(int r, int c, int h, int w) {
    return 0 <= r && r < h && 0 <= c && c < w;
}

namespace internal {

template <int N>
struct NeighborList {
    std::array<std::pair<int, int>, N> items_{};
    int len_ = 0;

    void push(int r, int c) { items_[len_++] = {r, c}; }
    auto begin() const { return items_.begin(); }
    auto end() const { return items_.begin() + len_; }
    int size() const { return len_; }
    bool empty() const { return len_ == 0; }
};

}  // namespace internal

// 盤面内の4近傍・8近傍座標をヒープ確保なしで列挙
// 時間: O(1), 空間: O(1)
// 事前条件: h >= 0, w >= 0
inline internal::NeighborList<4> adj4(int r, int c, int h, int w) {
    assert(h >= 0 && w >= 0);
    internal::NeighborList<4> res;
    for (int d = 0; d < 4; ++d) {
        int nr = r + dr4[d];
        int nc = c + dc4[d];
        if (in_grid(nr, nc, h, w)) res.push(nr, nc);
    }
    return res;
}

inline internal::NeighborList<8> adj8(int r, int c, int h, int w) {
    assert(h >= 0 && w >= 0);
    internal::NeighborList<8> res;
    for (int d = 0; d < 8; ++d) {
        int nr = r + dr8[d];
        int nc = c + dc8[d];
        if (in_grid(nr, nc, h, w)) res.push(nr, nc);
    }
    return res;
}

// 1次元配列ベースの2次元グリッド
// 空間: O(HW), 各アクセス: O(1), 変形系: O(HW)
// 注意: std::vector<bool> 回避のため bool グリッドには char / int を使用すること
template <class T>
struct Grid {
    Grid() : h_(0), w_(0) {}

    // 事前条件: h >= 0, w >= 0
    Grid(int h, int w, const T& init = T()) : h_(h), w_(w), data_(h * w, init) { assert(h >= 0 && w >= 0); }

    // 事前条件: 全行のサイズが一致すること
    Grid(const std::vector<std::vector<T>>& v) : h_(int(v.size())), w_(h_ == 0 ? 0 : int(v[0].size())) {
        data_.reserve(h_ * w_);
        for (int r = 0; r < h_; ++r) {
            assert(int(v[r].size()) == w_);
            for (int c = 0; c < w_; ++c)
                data_.push_back(v[r][c]);
        }
    }

    // 事前条件: 全行の長さが一致すること
    Grid(const std::vector<std::string>& s) : h_(int(s.size())), w_(h_ == 0 ? 0 : int(s[0].size())) {
        data_.reserve(h_ * w_);
        for (int r = 0; r < h_; ++r) {
            assert(int(s[r].size()) == w_);
            for (int c = 0; c < w_; ++c)
                data_.push_back(T(s[r][c]));
        }
    }

    int h() const { return h_; }
    int w() const { return w_; }
    int size() const { return h_ * w_; }
    bool empty() const { return data_.empty(); }

    bool in(int r, int c) const { return in_grid(r, c, h_, w_); }

    int id(int r, int c) const {
        assert(in(r, c));
        return r * w_ + c;
    }

    std::pair<int, int> pos(int idx) const {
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

    internal::NeighborList<4> adj4(int r, int c) const { return ::adj4(r, c, h_, w_); }
    internal::NeighborList<8> adj8(int r, int c) const { return ::adj8(r, c, h_, w_); }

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

namespace internal {

template <int D, class F>
Grid<int> grid_bfs_impl(int h, int w, const std::vector<std::pair<int, int>>& starts, const std::array<int, D>& dr,
                        const std::array<int, D>& dc, F passable) {
    assert(h >= 0 && w >= 0);
    Grid<int> dist(h, w, -1);
    std::queue<std::pair<int, int>> q;
    for (auto [sr, sc] : starts) {
        assert(in_grid(sr, sc, h, w));
        if (dist(sr, sc) == -1) {
            dist(sr, sc) = 0;
            q.emplace(sr, sc);
        }
    }
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        int nd = dist(r, c) + 1;
        for (int d = 0; d < D; ++d) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (in_grid(nr, nc, h, w) && dist(nr, nc) == -1 && passable(nr, nc)) {
                dist(nr, nc) = nd;
                q.emplace(nr, nc);
            }
        }
    }
    return dist;
}

template <int D, class F>
Grid<int> grid_01bfs_impl(int h, int w, const std::vector<std::pair<int, int>>& starts, const std::array<int, D>& dr,
                          const std::array<int, D>& dc, F step_cost) {
    assert(h >= 0 && w >= 0);
    Grid<int> dist(h, w, -1);
    std::deque<std::pair<int, int>> dq;
    for (auto [sr, sc] : starts) {
        assert(in_grid(sr, sc, h, w));
        if (dist(sr, sc) == -1) {
            dist(sr, sc) = 0;
            dq.emplace_back(sr, sc);
        }
    }
    while (!dq.empty()) {
        auto [r, c] = dq.front();
        dq.pop_front();
        int cur = dist(r, c);
        for (int d = 0; d < D; ++d) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (!in_grid(nr, nc, h, w)) continue;
            int w_cost = step_cost(r, c, nr, nc);
            if (w_cost < 0) continue;
            assert(w_cost <= 1);
            int nd = cur + w_cost;
            if (dist(nr, nc) == -1 || nd < dist(nr, nc)) {
                dist(nr, nc) = nd;
                if (w_cost == 0) {
                    dq.emplace_front(nr, nc);
                } else {
                    dq.emplace_back(nr, nc);
                }
            }
        }
    }
    return dist;
}

}  // namespace internal

// 4近傍 BFS（始点は距離0、遷移先が passable(r, c) == true なら移動、未到達は -1）
// 時間: O(HW), 空間: O(HW)
// 事前条件: starts の全座標が [0, h) x [0, w) に含まれること
template <class F>
Grid<int> grid_bfs(int h, int w, const std::vector<std::pair<int, int>>& starts, F passable) {
    return internal::grid_bfs_impl<4>(h, w, starts, dr4, dc4, passable);
}

template <class F>
Grid<int> grid_bfs(int h, int w, std::pair<int, int> start, F passable) {
    return internal::grid_bfs_impl<4>(h, w, {start}, dr4, dc4, passable);
}

template <class T, class F>
Grid<int> grid_bfs(const Grid<T>& g, const std::vector<std::pair<int, int>>& starts, F passable) {
    return internal::grid_bfs_impl<4>(g.h(), g.w(), starts, dr4, dc4, passable);
}

template <class T, class F>
Grid<int> grid_bfs(const Grid<T>& g, std::pair<int, int> start, F passable) {
    return internal::grid_bfs_impl<4>(g.h(), g.w(), {start}, dr4, dc4, passable);
}

// 8近傍 BFS
// 時間: O(HW), 空間: O(HW)
// 事前条件: starts の全座標が [0, h) x [0, w) に含まれること
template <class F>
Grid<int> grid_bfs8(int h, int w, const std::vector<std::pair<int, int>>& starts, F passable) {
    return internal::grid_bfs_impl<8>(h, w, starts, dr8, dc8, passable);
}

template <class F>
Grid<int> grid_bfs8(int h, int w, std::pair<int, int> start, F passable) {
    return internal::grid_bfs_impl<8>(h, w, {start}, dr8, dc8, passable);
}

template <class T, class F>
Grid<int> grid_bfs8(const Grid<T>& g, const std::vector<std::pair<int, int>>& starts, F passable) {
    return internal::grid_bfs_impl<8>(g.h(), g.w(), starts, dr8, dc8, passable);
}

template <class T, class F>
Grid<int> grid_bfs8(const Grid<T>& g, std::pair<int, int> start, F passable) {
    return internal::grid_bfs_impl<8>(g.h(), g.w(), {start}, dr8, dc8, passable);
}

// 4近傍 0-1 BFS（step_cost(r, c, nr, nc) が < 0 なら通行不可、0 または 1 を返す）
// 時間: O(HW), 空間: O(HW)
// 事前条件: starts の全座標が [0, h) x [0, w) に含まれること
template <class F>
Grid<int> grid_01bfs(int h, int w, const std::vector<std::pair<int, int>>& starts, F step_cost) {
    return internal::grid_01bfs_impl<4>(h, w, starts, dr4, dc4, step_cost);
}

template <class F>
Grid<int> grid_01bfs(int h, int w, std::pair<int, int> start, F step_cost) {
    return internal::grid_01bfs_impl<4>(h, w, {start}, dr4, dc4, step_cost);
}

template <class T, class F>
Grid<int> grid_01bfs(const Grid<T>& g, const std::vector<std::pair<int, int>>& starts, F step_cost) {
    return internal::grid_01bfs_impl<4>(g.h(), g.w(), starts, dr4, dc4, step_cost);
}

template <class T, class F>
Grid<int> grid_01bfs(const Grid<T>& g, std::pair<int, int> start, F step_cost) {
    return internal::grid_01bfs_impl<4>(g.h(), g.w(), {start}, dr4, dc4, step_cost);
}

// 2次元累積和・2次元いもす法
// 構築: O(HW), 矩形和/矩形加算: O(1), 空間: O(HW)
template <class T = long>
struct PrefixSum2D {
    PrefixSum2D() : h_(0), w_(0) {}

    // 事前条件: h >= 0, w >= 0
    PrefixSum2D(int h, int w) : h_(h), w_(w), data_((h + 1) * (w + 1), T(0)) { assert(h >= 0 && w >= 0); }

    template <class U>
    PrefixSum2D(const Grid<U>& g) : PrefixSum2D(g.h(), g.w()) {
        for (int r = 0; r < h_; ++r) {
            for (int c = 0; c < w_; ++c)
                add(r, c, T(g(r, c)));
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
        assert(in_grid(r, c, h_, w_));
        data_[(r + 1) * (w_ + 1) + (c + 1)] += val;
    }

    // 2次元いもす法用: 半開区間 [r1, r2) x [c1, c2) に val を一括加算（build() 前に呼ぶ）
    // 事前条件: 0 <= r1 <= r2 <= h_ && 0 <= c1 <= c2 <= w_
    void add_rect(int r1, int c1, int r2, int c2, const T& val) {
        assert(0 <= r1 && r1 <= r2 && r2 <= h_);
        assert(0 <= c1 && c1 <= c2 && c2 <= w_);
        if (r1 == r2 || c1 == c2) return;
        add(r1, c1, val);
        if (r2 < h_) add(r2, c1, -val);
        if (c2 < w_) add(r1, c2, -val);
        if (r2 < h_ && c2 < w_) add(r2, c2, val);
    }

    void build() {
        for (int r = 1; r <= h_; ++r) {
            for (int c = 1; c <= w_; ++c) {
                data_[r * (w_ + 1) + c] +=
                    data_[(r - 1) * (w_ + 1) + c] + data_[r * (w_ + 1) + (c - 1)] - data_[(r - 1) * (w_ + 1) + (c - 1)];
            }
        }
    }

    // 累積和用: build() 後に半開区間 [r1, r2) x [c1, c2) の総和を取得
    // 事前条件: 0 <= r1 <= r2 <= h_ && 0 <= c1 <= c2 <= w_
    T sum(int r1, int c1, int r2, int c2) const {
        assert(0 <= r1 && r1 <= r2 && r2 <= h_);
        assert(0 <= c1 && c1 <= c2 && c2 <= w_);
        return data_[r2 * (w_ + 1) + c2] - data_[r1 * (w_ + 1) + c2] - data_[r2 * (w_ + 1) + c1] + data_[r1 * (w_ + 1) + c1];
    }

    // いもす法用（または [0, r+1) x [0, c+1) の累積和）: build() 後のマス (r, c) の値を取得
    T get(int r, int c) const {
        assert(in_grid(r, c, h_, w_));
        return data_[(r + 1) * (w_ + 1) + (c + 1)];
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "PrefixSum2D(" << h_ << "x" << w_ << "):\n";
        for (int r = 0; r < h_; ++r) {
            for (int c = 0; c < w_; ++c) {
                if (c > 0) std::cerr << ' ';
                std::cerr << data_[(r + 1) * (w_ + 1) + (c + 1)];
            }
            std::cerr << '\n';
        }
#endif
    }

   private:
    int h_, w_;
    std::vector<T> data_;
};
