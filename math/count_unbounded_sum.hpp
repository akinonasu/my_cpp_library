#pragma once
#include <cassert>
#include <numeric>
#include <vector>
#include "polynomial/bostan_mori.hpp"
#include "polynomial/polynomial_product.hpp"

// 正の重み w[i] に対し Σ w[i]*x[i] = target となる非負整数ベクトル x の個数を法 998244353 で返す。
// 同じ重みでも添字で区別する（選ぶ順序は数えない）。target < 0 なら 0、target = 0 なら 1、空で正の target なら 0。
// target より大きい重みは除く。有効重みがなく target > 0、またはその最大公約数 g で target が割り切れなければ 0。
// それ以外の target > 0 では、重みを g で割った後の総和 D <= 2^22-1。
// 有効重み数 m、重み上限 W、縮約後の目標 T として、時間 O(n log(W+2) + D log(D+2)(log(m+2)+log(T+2)))、追加空間 O(D+1)。
inline int count_unbounded_sum(const std::vector<int>& weights, long target) {
    int g = 0;
    for (int w : weights) {
        assert(w > 0);
        if (w <= target) g = std::gcd(g, w);
    }
    if (target <= 0) return target == 0;
    if (!g || target % g != 0) return 0;

    // 分母の次数を先に確かめる。大きすぎる重みは配列を確保しない。
    [[maybe_unused]] constexpr int max_degree = (1 << 22) - 1;
    [[maybe_unused]] int degree = 0;
    int m = 0;
    for (int w : weights) {
        if (w > target) continue;
        int d = w / g;
        assert(d <= max_degree - degree);
        degree += d;
        ++m;
    }

    // 各変数の母関数は 1 / (1-z^(w/g))。積の target/g 次係数を求める。
    std::vector<std::vector<int>> factors;
    factors.reserve(m);
    for (int w : weights) {
        if (w > target) continue;
        auto& f = factors.emplace_back(w / g + 1);
        f.front() = 1;
        f.back() = -1;
    }
    return bostan_mori({1}, polynomial_product(factors), target / g);
}
