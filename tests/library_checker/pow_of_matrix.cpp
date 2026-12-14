#include "math/matrix.hpp"
#include "math/modint.hpp"

#include <iostream>

// 法 998244353 の正方行列の k 乗。k = 0 では単位行列を出力する。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    long k;
    std::cin >> n >> k;
    Matrix<mint> a(n, n);
    for (int i = 0; i < n; ++i)
        for (auto& x : a[i]) std::cin >> x;
    auto b = a.pow(k);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) std::cout << b[i][j] << (j + 1 == n ? '\n' : ' ');
}
