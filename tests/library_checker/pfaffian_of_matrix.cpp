#include "math/modint.hpp"
#include "math/pfaffian.hpp"

#include <iostream>

// 入力の N は組の数。行列の一辺は 2N。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    Matrix<mint> a(2 * n, 2 * n);
    for (int i = 0; i < 2 * n; ++i)
        for (auto& x : a[i]) std::cin >> x;
    std::cout << pfaffian(a) << '\n';
}
