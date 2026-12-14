#include "math/matrix.hpp"
#include "math/modint.hpp"

#include <iostream>

// 法 998244353 の行列式。行交換による符号の反転も det() が処理する。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    Matrix<mint> a(n, n);
    for (int i = 0; i < n; ++i)
        for (auto& x : a[i]) std::cin >> x;
    std::cout << a.det() << '\n';
}
