#include "math/convolution/convolution.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    mint a, r;
    std::cin >> n >> m >> a >> r;
    std::vector<mint> f(n);
    for (auto& x : f) std::cin >> x;
    if (a == 0 || r == 0 || r == 1 || m == 1) {
        // r = 0 の評価点は a, 0, 0, ...。ほかは最初の値だけでよい。
        mint y = 0;
        for (int j = n - 1; j >= 0; --j) y = y * a + f[j];
        for (int i = 0; i < m; ++i) std::cout << (i > 0 && r == 0 ? f[0] : y) << (i + 1 == m ? '\n' : ' ');
        return 0;
    }

    // T(k) = k(k-1)/2 とすると ij = T(i+j) - T(i) - T(j)。
    // 係数を逆順に置き、畳み込みの n-1+i 番目で r^T(i+j) を掛ける。
    auto powers = [](mint q, int len) {
        std::vector<mint> t(len, 1);
        mint step = 1;
        for (int i = 1; i < len; ++i) {
            t[i] = t[i - 1] * step;
            step *= q;
        }
        return t;
    };
    auto scale = powers(r.inv(), std::max(n, m));
    mint p = 1;
    for (int j = 0; j < n; ++j) {
        f[j] *= p * scale[j];
        p *= a;
    }
    std::reverse(f.begin(), f.end());
    auto c = convolution(f, powers(r, n + m - 1));
    for (int i = 0; i < m; ++i) std::cout << c[n - 1 + i] * scale[i] << (i + 1 == m ? '\n' : ' ');
}
