#include "math/geometric_power_sum.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int k, m;
    std::cin >> k >> m;
    // N から M × 10007 の倍数を引いても、商の 10007 による余りは変わらない。
    dmint::set_mod(m * 10007);
    dmint value = 0;
    for (int i = 0; i < k; ++i) {
        int digit, len;
        std::cin >> digit >> len;
        // len 桁左にずらしてから、同じ数字を len 個並べた値を加える。9 の逆元は不要。
        auto [shift, repunit] = geometric_power_sum(dmint(10), len);
        value = value * shift + digit * repunit;
    }
    std::cout << value.val() / m << '\n';
}
