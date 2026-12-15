#include "math/matrix.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    int a, m;
    long x;
    std::cin >> a >> x >> m;
    dmint::set_mod(m);

    // 初項からの和を s = 0 から s ← a * s + 1 で更新すれば、a - 1 で割らずに済む。
    // 列ベクトル (0, 1) に x 回作用させた第 1 成分は、行列の x 乗の右上。
    Matrix<dmint> trans{{a, 1}, {0, 1}};
    std::cout << trans.pow(x)[0][1] << '\n';
}
