#include "math/modint.hpp"
#include "math/multiplicative_order.hpp"

#include <iostream>
#include <numeric>

int main() {
    int a, b;
    long k;
    std::cin >> a >> b >> k;

    // 9 が d 桁並ぶ数は 10^d - 1。a で割り切れる桁数は 10 の位数の正の倍数。
    long x = multiplicative_order(10, a);
    long y = multiplicative_order(10, b);
    if (x == -1 || (y != -1 && x % y == 0)) {
        std::cout << -1 << '\n';
        return 0;
    }
    if (y != -1) {
        // d = x * i が y の倍数になるのは i が period の倍数のとき。採用する period - 1 個ごとに 1 個飛ばす。
        long period = y / std::gcd(x, y);
        k += (k - 1) / (period - 1);
    }
    std::cout << mint(10).pow(x * k) - 1 << '\n';
}
