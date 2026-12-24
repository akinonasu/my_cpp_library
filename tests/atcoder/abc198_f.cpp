#include "math/count_unbounded_sum.hpp"
#include "math/modint.hpp"

#include <initializer_list>
#include <iostream>

int main() {
    long s;
    std::cin >> s;
    // 最初に各面から 1 を引く。回転で同じ閉路に属する面には同じ非負整数を書く。
    auto fixed_count = [&](std::initializer_list<int> cycle_lengths) {
        return mint(count_unbounded_sum(cycle_lengths, s - 6));
    };

    // 立方体の 24 回転は恒等、面の中心軸の 90/180 度、辺の中点軸の 180 度、
    // 頂点の対角軸の 120 度。各回転で不変な書き方の数を平均する。
    mint ans = fixed_count({1, 1, 1, 1, 1, 1}) +
               6 * fixed_count({1, 1, 4}) +
               3 * fixed_count({1, 1, 2, 2}) +
               6 * fixed_count({2, 2, 2}) +
               8 * fixed_count({3, 3});
    std::cout << ans / 24 << '\n';
}
