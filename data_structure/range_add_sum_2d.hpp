#pragma once
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <type_traits>
#include <vector>

// 初期値 0 の密な盤面に対する矩形加算・矩形和。行・列の順で [r1, r2) × [c1, c2)。
// h, w >= 0。空矩形への加算は何もせず、和は T{} を返す。
// 整数型（bool を除く）では求める和が T に収まればよい。内部は符号なし整数の剰余演算。
// ModInt などでは T{} が 0 で、座標からの変換・加減乗算ができ、途中の計算も T に収まること。
// 構築・空間 O(hw+1)、加算・和 O(log(h+2) log(w+2))。各マスに 4 個分の係数を持つ。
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
    };

   public:
    RangeAddSum2D(int h, int w) : h_(h), w_(w) {
        assert(h >= 0 && w >= 0);
        data_.resize(std::size_t(h) * w);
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
        S rv = S(r) * v, cv = S(c) * v, rcv = S(c) * rv;
        for (int i = r; i < h_; i |= i + 1) {
            auto* row = data_.data() + std::size_t(i) * w_;
            for (int j = c; j < w_; j |= j + 1) {
                row[j].v += v;
                row[j].rv += rv;
                row[j].cv += cv;
                row[j].rcv += rcv;
            }
        }
    }

    S prefix(int r, int c) const {
        if (r == 0 || c == 0) return S{};
        Node s;
        for (int i = r; i > 0; i &= i - 1) {
            const auto* row = data_.data() + std::size_t(i - 1) * w_;
            for (int j = c; j > 0; j &= j - 1) {
                s.v += row[j - 1].v;
                s.rv += row[j - 1].rv;
                s.cv += row[j - 1].cv;
                s.rcv += row[j - 1].rcv;
            }
        }
        // 差分 (i, j, v) は接頭矩形で (r-i)(c-j)v 回ぶん寄与する。
        return S(r) * S(c) * s.v - S(c) * s.rv - S(r) * s.cv + s.rcv;
    }
};
