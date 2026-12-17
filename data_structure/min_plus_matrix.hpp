#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>

namespace monoid {

// 小さな D 状態の最小コスト DP を合成する非可換モノイド。a[i][j] は i から j へのコスト。
// 初期値は全て inf（遷移不可）。e() は対角だけ 0。op(a, b) は a の後に b を適用する。
// 途中の有限な候補和は全て long に収まり inf 未満とする。負のコストも使える。
// 構築・e・apply は O(D^2)、op は O(D^3)、行列の空間は O(D^2)。
template <int D>
struct MinPlusMatrix {
    static_assert(D > 0);
    using S = MinPlusMatrix;
    using Row = std::array<long, D>;
    static constexpr bool commutative = false;
    static constexpr long inf = std::numeric_limits<long>::max();

    MinPlusMatrix() {
        for (auto& row : data_) row.fill(inf);
    }

    Row& operator[](int i) { return data_[i]; }
    const Row& operator[](int i) const { return data_[i]; }
    bool operator==(const S&) const = default;

    // 行ベクトル dp を 1 段進める。到達不能な状態は入出力とも inf。
    Row apply(const Row& dp) const {
        Row next;
        next.fill(inf);
        for (int i = 0; i < D; ++i) {
            if (dp[i] == inf) continue;
            for (int j = 0; j < D; ++j) {
                if (data_[i][j] == inf) continue;
                __int128_t cost = __int128_t(dp[i]) + data_[i][j];
                assert(std::numeric_limits<long>::lowest() <= cost && cost < inf);
                next[j] = std::min(next[j], long(cost));
            }
        }
        return next;
    }

    static S op(const S& a, const S& b) {
        S c;
        for (int i = 0; i < D; ++i) c[i] = b.apply(a[i]);
        return c;
    }

    static S e() {
        S x;
        for (int i = 0; i < D; ++i) x[i][i] = 0;
        return x;
    }

    friend std::ostream& operator<<(std::ostream& os, const S& x) {
        os << '[';
        for (int i = 0; i < D; ++i) {
            if (i) os << "; ";
            for (int j = 0; j < D; ++j) {
                if (j) os << ' ';
                if (x[i][j] == inf) os << "inf";
                else os << x[i][j];
            }
        }
        return os << ']';
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << *this << '\n';
#endif
    }

   private:
    std::array<Row, D> data_;
};

} // namespace monoid
