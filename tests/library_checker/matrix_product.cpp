#include "math/matrix.hpp"
#include "math/modint.hpp"

#include <iostream>

// 法 998244353 の長方行列の積。各項を mint で計算し、内積の総和の桁あふれを防ぐ。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, k;
    std::cin >> n >> m >> k;
    Matrix<mint> a(n, m), b(m, k);
    for (int i = 0; i < n; ++i)
        for (auto& x : a[i]) std::cin >> x;
    for (int i = 0; i < m; ++i)
        for (auto& x : b[i]) std::cin >> x;
    auto c = a * b;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < k; ++j) std::cout << c[i][j] << (j + 1 == k ? '\n' : ' ');
}
