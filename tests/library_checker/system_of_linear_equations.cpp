#include "math/matrix.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

// Ax = b の特解と、Ax = 0 の解空間の基底を出力する。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    Matrix<mint> a(n, m);
    for (int i = 0; i < n; ++i)
        for (auto& x : a[i]) std::cin >> x;
    std::vector<mint> b(n);
    for (auto& x : b) std::cin >> x;
    auto [ok, x, basis] = a.solve_all(b);
    if (!ok) {
        std::cout << -1 << '\n';
        return 0;
    }
    auto print = [&](const std::vector<mint>& v) {
        for (int i = 0; i < m; ++i) std::cout << v[i] << (i + 1 == m ? '\n' : ' ');
    };
    std::cout << basis.size() << '\n';
    print(x);
    for (const auto& v : basis) print(v);
}
