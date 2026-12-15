#include "math/characteristic_polynomial.hpp"
#include "math/modint.hpp"

#include <cassert>
#include <random>
#include <vector>

int main() {
    using M = Matrix<mint>;
    using P = std::vector<mint>;
    assert(characteristic_polynomial(M{}) == P{1});
    assert(characteristic_polynomial(M{{7}}) == P({-7, 1}));
    assert(characteristic_polynomial(M{{1, 2}, {3, 4}}) == P({-2, -5, 1}));
    assert(characteristic_polynomial(M{{2, 0, 0}, {0, 2, 0}, {0, 0, -3}}) == P({12, -8, -1, 1}));
    assert(characteristic_polynomial(M{{2, 1, 0}, {0, 2, 1}, {0, 0, 2}}) == P({-8, 12, -6, 1}));
    // 第 1 列で行・列の入れ替えが必要な巡回置換。特性多項式は x^3 - 1。
    assert(characteristic_polynomial(M{{0, 1, 0}, {0, 0, 1}, {1, 0, 0}}) == P({-1, 0, 0, 1}));

    // 標数より大きい次数でも使える。2 元体上で (x + 1)^4 = x^4 + 1。
    using F = StaticModInt<2>;
    assert(characteristic_polynomial(Matrix<F>::identity(4)) == std::vector<F>({1, 0, 0, 0, 1}));

    // n + 1 点で行列式を直接求めて、全係数の一致を検証する。行の重複で特異な例も作る。
    std::mt19937 rng(830);
    for (int n = 0; n <= 10; ++n) {
        for (int trial = 0; trial < 100; ++trial) {
            M a(n, n);
            for (int i = 0; i < n; ++i)
                for (auto& v : a[i]) v = trial % 2 ? rng() : rng() % 3;
            if (n >= 2 && trial % 4 == 0) a[n - 1] = a[0];
            auto p = characteristic_polynomial(a);
            assert(int(p.size()) == n + 1 && p[n] == 1);
            for (int x = 0; x <= n; ++x) {
                M b = a;
                for (int i = 0; i < n; ++i) b[i][i] -= x;
                mint y = 0;
                for (int i = n; i >= 0; --i) y = y * x + p[i];
                assert(y == (n % 2 ? -b.det() : b.det()));
            }
        }
    }
}
