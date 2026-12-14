#include "math/matrix.hpp"
#include "math/modint.hpp"

#include <iostream>

// 正則なときだけ、法 998244353 での逆行列を出力する。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    Matrix<mint> a(n, n);
    for (int i = 0; i < n; ++i)
        for (auto& x : a[i]) std::cin >> x;
    auto [ok, inv] = a.inverse();
    if (!ok) {
        std::cout << -1 << '\n';
        return 0;
    }
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) std::cout << inv[i][j] << (j + 1 == n ? '\n' : ' ');
}
