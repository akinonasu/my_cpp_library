#include "math/convolution/divisor_convolution.hpp"
#include "utility/util.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<long> p(n, 1), q(n);
    for (long& a : q) std::cin >> a;
    long first = q[0];

    // 目標を x とすると、各位置の増分 x - A_i は i の倍数を選ぶ回数の和。
    // 係数と定数を別々に逆変換すると、各操作の回数は p[i] * x - q[i] になる。
    multiple_zeta_transform(p, true);
    multiple_zeta_transform(q, true);

    // 全操作の回数が非負となる整数 x の範囲を求める。
    long lo = 0, hi = std::numeric_limits<long>::max();
    for (int i = 0; i < n; ++i) {
        if (p[i] > 0) lo = std::max(lo, div_ceil(q[i], p[i]));
        else if (p[i] < 0) hi = std::min(hi, div_floor(q[i], p[i]));
        else if (q[i] > 0) {
            std::cout << -1 << '\n';
            return 0;
        }
    }

    // どの操作でも先頭が 1 増えるため、操作回数は x - A_1。
    std::cout << (lo <= hi ? lo - first : -1) << '\n';
}
