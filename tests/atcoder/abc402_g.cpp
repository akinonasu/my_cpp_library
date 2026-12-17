#include "math/floor_sum_moments.hpp"

#include <cstdint>
#include <iostream>
#include <utility>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        long n, m, a, b1, b2;
        std::cin >> n >> m >> a >> b1 >> b2;
        if (b1 > b2) std::swap(b1, b2);
        auto x = floor_sum_moments(n, m, a, b1);
        auto y = floor_sum_moments(n, m, a, b2);

        // 余りの二乗 (a*i + b - m*商)² を展開する。答えは long に収まるが、途中は 128 bit が必要。
        __int128_t sum_i = __int128_t(n) * (n - 1) / 2;
        __int128_t sum_i2 = sum_i * (2 * n - 1) / 3;
        auto sum_squares = [&](long b, const FloorSumMoments& f) {
            auto linear_square = a * a * sum_i2 + 2 * a * b * sum_i + n * b * b;
            auto cross = a * f.weighted_sum + b * f.sum;
            return linear_square - 2 * m * cross + m * m * f.square_sum;
        };

        // b を d 増やすと、商が 1 増える回だけ余りの差が d-m、他は d。差の二乗和を引けば積和の 2 倍。
        long d = b2 - b1;
        auto wraps = y.sum - x.sum;
        auto diff = (n - wraps) * d * d + wraps * (m - d) * (m - d);
        std::cout << long((sum_squares(b1, x) + sum_squares(b2, y) - diff) / 2) << '\n';
    }
}
