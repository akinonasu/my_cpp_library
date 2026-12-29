#pragma once
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <type_traits>
#include <vector>

// 密な盤面に対する矩形加算・矩形和。行・列の順で [r1, r2) × [c1, c2)。
// 寸法だけなら初期値 0。長方形の二次元配列からは各値を T に変換して構築する。
// h, w >= 0。空矩形への加算は何もせず、和は T{} を返す。
// 整数型（bool を除く）では求める和が T に収まればよい。内部は符号なし整数の剰余演算。
// ModInt などでは T{} が 0 で、座標からの変換・加減乗算ができ、途中の計算も T に収まること。
// 構築 O(hw+1)（配列からは O(h+hw)）、空間 O(hw+1)、加算・和 O(log(h+2) log(w+2))。
template <class T = long>
struct RangeAddSum2D {
   private:
    static_assert(!std::is_same_v<T, bool>, "RangeAddSum2D does not support bool");

    // 小さい整数型も整数昇格で符号付きの乗算にならないようにする。
    static auto storage_value(T x) {
        if constexpr (std::is_same_v<T, __int128_t>) return static_cast<__uint128_t>(x);
        else if constexpr (std::is_integral_v<T>) return static_cast<std::make_unsigned_t<decltype(+x)>>(x);
        else return x;
    }

    using S = decltype(storage_value(T{}));

    struct Node {
        S v{}, rv{}, cv{}, rcv{};

        void add(const Node& x) {
            v += x.v;
            rv += x.rv;
            cv += x.cv;
            rcv += x.rcv;
        }
    };

    static Node corner(int r, int c, S v) {
        S rv = S(r) * v;
        return {v, rv, S(c) * v, S(c) * rv};
    }

   public:
    RangeAddSum2D(int h, int w) : h_(h), w_(w) {
        assert(h >= 0 && w >= 0);
        data_.resize(std::size_t(h) * w);
    }

    template <class U>
    explicit RangeAddSum2D(const std::vector<std::vector<U>>& a)
        : RangeAddSum2D(int(a.size()), a.empty() ? 0 : int(a[0].size())) {
        auto at = [&](int r, int c) {
            return r < 0 || c < 0 ? S{} : storage_value(T(a[r][c]));
        };
        // 二次元差分の各係数を、横・縦の順に Fenwick 木の親へ足し上げる。
        for (int r = 0; r < h_; ++r) {
            assert(int(a[r].size()) == w_);
            if (!w_) continue;
            auto* row = data_.data() + std::size_t(r) * w_;
            for (int c = 0; c < w_; ++c) {
                S v = at(r, c) - at(r - 1, c) - at(r, c - 1) + at(r - 1, c - 1);
                row[c] = corner(r, c, v);
            }
            for (int c = 0; c < w_; ++c) {
                int p = c | (c + 1);
                if (p < w_) row[p].add(row[c]);
            }
        }
        for (int r = 0; r < h_; ++r) {
            int p = r | (r + 1);
            if (p >= h_) continue;
            for (int c = 0; c < w_; ++c)
                data_[std::size_t(p) * w_ + c].add(data_[std::size_t(r) * w_ + c]);
        }
    }

    int height() const { return h_; }
    int width() const { return w_; }

    void add_rect(int r1, int c1, int r2, int c2, T x) {
        assert(0 <= r1 && r1 <= r2 && r2 <= h_ && 0 <= c1 && c1 <= c2 && c2 <= w_);
        if (r1 == r2 || c1 == c2) return;
        S v = storage_value(x);
        add_corner(r1, c1, v);
        add_corner(r1, c2, S{} - v);
        add_corner(r2, c1, S{} - v);
        add_corner(r2, c2, v);
    }

    T sum(int r1, int c1, int r2, int c2) const {
        assert(0 <= r1 && r1 <= r2 && r2 <= h_ && 0 <= c1 && c1 <= c2 && c2 <= w_);
        if (r1 == r2 || c1 == c2) return T{};
        return static_cast<T>(prefix(r2, c2) - prefix(r1, c2) - prefix(r2, c1) + prefix(r1, c1));
    }

    // 表示する各マスの値も T に収まること。
    void dump() const {
#ifdef LOCAL
        if constexpr (requires(T x) { std::cerr << x; }) {
            for (int i = 0; i < h_; ++i) {
                std::cerr << '[';
                for (int j = 0; j < w_; ++j) {
                    if (j) std::cerr << ' ';
                    if constexpr (std::is_integral_v<T>) std::cerr << +sum(i, j, i + 1, j + 1);
                    else std::cerr << sum(i, j, i + 1, j + 1);
                }
                std::cerr << "]\n";
            }
        } else {
            std::cerr << "RangeAddSum2D (h=" << h_ << ", w=" << w_ << ")\n";
        }
#endif
    }

   private:
    int h_, w_;
    std::vector<Node> data_;

    void add_corner(int r, int c, S v) {
        if (r == h_ || c == w_) return;
        Node x = corner(r, c, v);
        for (int i = r; i < h_; i |= i + 1) {
            auto* row = data_.data() + std::size_t(i) * w_;
            for (int j = c; j < w_; j |= j + 1) row[j].add(x);
        }
    }

    S prefix(int r, int c) const {
        if (r == 0 || c == 0) return S{};
        Node s;
        for (int i = r; i > 0; i &= i - 1) {
            const auto* row = data_.data() + std::size_t(i - 1) * w_;
            for (int j = c; j > 0; j &= j - 1) s.add(row[j - 1]);
        }
        // 差分 (i, j, v) は接頭矩形で (r-i)(c-j)v 回ぶん寄与する。
        return S(r) * S(c) * s.v - S(c) * s.rv - S(r) * s.cv + s.rcv;
    }
};
