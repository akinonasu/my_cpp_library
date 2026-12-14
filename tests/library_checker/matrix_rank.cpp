#include "math/matrix.hpp"
#include "math/modint.hpp"

#include <iostream>

// 法 998244353 の長方行列の階数。行数または列数が 0 でも rank() は 0 を返す。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    Matrix<mint> a(n, m);
    for (int i = 0; i < n; ++i)
        for (auto& x : a[i]) std::cin >> x;
    std::cout << a.rank() << '\n';
}
