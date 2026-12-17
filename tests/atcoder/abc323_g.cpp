#include "math/determinant_linear.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> p(n);
    for (int& x : p) std::cin >> x;

    // 転倒辺の重みを x、それ以外を 1 とし、ラプラシアンから最後の行と列を除く。
    Matrix<mint> a(n - 1, n - 1), b(n - 1, n - 1);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            auto& m = p[i] > p[j] ? b : a;
            ++m[i][i];
            if (j == n - 1) continue;
            ++m[j][j];
            --m[i][j];
            --m[j][i];
        }
    }

    // 行列木定理より、x^k の係数が転倒辺をちょうど k 本使う全域木の個数。
    auto ans = determinant_linear(a, b);
    for (int k = 0; k < n; ++k) std::cout << ans[k] << (k + 1 == n ? '\n' : ' ');
}
