#include "math/floor_sum.hpp"
#include "math/stern_brocot_tree.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr long mod = 998244353;
    int t;
    std::cin >> t;
    while (t--) {
        long n, a;
        std::cin >> n >> a;

        // 分母 n 以下で √a 以下の最大の分数 p/q を取る。
        // i <= n なら floor(i√a)/i <= p/q <= √a なので、i 倍して切り捨てた値は一致する。
        auto [p, q] = sqrt_bounds(a, n).first;
        // 総和は long を超え得るので、整数部の寄与だけ先に法を取る。i = 0 の項は 0。
        long whole = n * (n + 1) / 2 % mod * (p / q);
        long rest = floor_sum(n + 1, q, p % q, 0);
        std::cout << (whole + rest) % mod << '\n';
    }
}
