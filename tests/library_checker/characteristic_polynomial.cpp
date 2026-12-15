#include "math/characteristic_polynomial.hpp"
#include "math/modint.hpp"

#include <iostream>

// 特性多項式 det(xI - A) の係数を定数項から出力する。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    Matrix<mint> a(n, n);
    for (int i = 0; i < n; ++i)
        for (auto& x : a[i]) std::cin >> x;
    auto p = characteristic_polynomial(a);
    for (int i = 0; i <= n; ++i) std::cout << p[i] << (i == n ? '\n' : ' ');
}
