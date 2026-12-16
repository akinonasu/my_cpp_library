#pragma once
#include <algorithm>
#include <limits>
#include <numeric>
#include <type_traits>

// 区間集計で共有する可換モノイド。S は要素型、op は結合演算、e() は空区間の値。
// Sum は途中の和も T に収まること。Min, Max は有限の数値、Gcd は非負整数、Xor, And, Or は整数用。
// op, e は固定長の数値で時間・空間 O(1)（Gcd の op は値の上限を V として時間 O(log(V+2))）。
namespace monoid {

template <class T = long>
struct Min {
    using S = T;
    static constexpr bool commutative = true;
    static constexpr T op(T a, T b) { return std::min(a, b); }
    static constexpr T e() { return std::numeric_limits<T>::max(); }
};

template <class T = long>
struct Max {
    using S = T;
    static constexpr bool commutative = true;
    static constexpr T op(T a, T b) { return std::max(a, b); }
    static constexpr T e() { return std::numeric_limits<T>::lowest(); }
};

template <class T = long>
struct Sum {
    using S = T;
    static constexpr bool commutative = true;
    static constexpr T op(T a, T b) { return a + b; }
    static constexpr T e() { return T{0}; }
};

template <class T = long>
struct Gcd {
    using S = T;
    static constexpr bool commutative = true;
    static constexpr T op(T a, T b) { return std::gcd(a, b); }
    static constexpr T e() { return T{0}; }
};

template <class T = long>
struct Xor {
    using S = T;
    static constexpr bool commutative = true;
    static constexpr T op(T a, T b) { return a ^ b; }
    static constexpr T e() { return T{0}; }
};

template <class T = long>
struct And {
    using S = T;
    static constexpr bool commutative = true;
    static constexpr T op(T a, T b) { return a & b; }
    static constexpr T e() {
        if constexpr (std::is_same_v<T, bool>)
            return true;
        else
            return ~T{0};
    }
};

template <class T = long>
struct Or {
    using S = T;
    static constexpr bool commutative = true;
    static constexpr T op(T a, T b) { return a | b; }
    static constexpr T e() { return T{0}; }
};

} // namespace monoid
