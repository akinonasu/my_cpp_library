#include "math/quotient_ranges.hpp"

#include <iostream>

int main() {
    long n;
    std::cin >> n;

    // k の約数 d を選ぶ代わりに、d * i <= n を満たす正整数の組の積を足す。
    // d が [l, r) にあるとき、i の上限 q は一定なので、2 つの等差数列の和を掛ける。
    long ans = 0;
    for_each_quotient(n, [&](long l, long r, long q) {
        long sum_d = (l + r - 1) * (r - l) / 2;
        long sum_i = q * (q + 1) / 2;
        ans += sum_d * sum_i;
    });
    std::cout << ans << '\n';
}
