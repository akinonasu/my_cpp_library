#include "math/convolution/divisor_convolution.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<mint1000000007> f(k);
    // 全要素が d の倍数となる数列の個数から、gcd がちょうど d の個数を求める。
    for (int d = 1; d <= k; ++d) f[d - 1] = mint1000000007(k / d).pow(n);
    multiple_zeta_transform(f, true);
    mint1000000007 ans = 0;
    for (int d = 1; d <= k; ++d) ans += f[d - 1] * d;
    std::cout << ans << '\n';
}
