#include "math/combination.hpp"
#include "math/convolution/convolution.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int k;
    std::cin >> k;
    Combination<mint> comb(k + 1);
    std::vector<mint> f{1};
    for (int i = 0; i < 26; ++i) {
        int c;
        std::cin >> c;
        // この文字を j 個使う項の係数を 1/j! にして、長さ別に掛け合わせる。
        std::vector<mint> g(std::min(c, k) + 1);
        for (int j = 0; j < int(g.size()); ++j) g[j] = comb.inv_fact(j);
        f = convolution(f, g);
        f.resize(k + 1);
    }

    // 長さ n の並べ方は n! / (各文字の個数の階乗の積)。空文字列は除く。
    mint ans = 0;
    for (int n = 1; n <= k; ++n) ans += f[n] * comb.fact(n);
    std::cout << ans << '\n';
}
