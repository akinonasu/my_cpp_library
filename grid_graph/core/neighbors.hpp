#pragma once
#include <array>
#include <cassert>
#include <utility>

// 0 始まりの (行, 列)。盤面の各寸法とマス数は int に収まること。
using GridPos = std::pair<int, int>;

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
    std::array<GridPos, N> items_{};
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
