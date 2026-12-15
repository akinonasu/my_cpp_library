#include "math/adjugate_matrix.hpp"
#include "math/modint.hpp"

#include <iostream>

// 法 998244353 で、特異行列も含めて余因子行列を出力する。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    Matrix<mint> a(n, n);
    for (int i = 0; i < n; ++i)
        for (auto& x : a[i]) std::cin >> x;
    auto b = adjugate_matrix(a);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) std::cout << b[i][j] << (j + 1 == n ? '\n' : ' ');
}
