#include "math/combination.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <iostream>

int main() {
    int a, b, c;
    std::cin >> a >> b >> c;
    // 2 を先に並べると、両端を含む各隙間には 1 と 3 の片方しか置けない。
    int gaps = b + 1;
    Combination<mint> comb(gaps + std::max(a, c));
    mint ans = 0;
    for (int k = 1; k <= std::min(a, gaps - 1); ++k) {
        // 1 を置く k か所には最低 1 個ずつ。3 は残りの隙間に 0 個以上ずつ配る。
        ans += comb.C(gaps, k) * comb.C(a - 1, k - 1) * comb.H(gaps - k, c);
    }
    std::cout << ans << '\n';
}
