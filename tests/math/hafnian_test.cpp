#include "math/hafnian.hpp"
#include "math/modint.hpp"

#include <bit>
#include <cassert>
#include <random>
#include <vector>

// 先頭の頂点の相手を 1 つ選び、残った頂点集合で同様に数える。
template <class T>
void check(const Matrix<T>& a) {
    int n = a.height();
    std::vector<T> dp(1 << n);
    dp[0] = 1;
    for (unsigned mask = 1; mask < (1u << n); ++mask) {
        int i = std::countr_zero(mask);
        unsigned rest = mask & (mask - 1);
        for (unsigned s = rest; s; s &= s - 1) {
            int j = std::countr_zero(s);
            dp[mask] += a[i][j] * dp[rest ^ (1u << j)];
        }
    }
    assert(hafnian(a) == dp.back());
}

int main() {
    check(Matrix<long>{});
    check(Matrix<long>{{7}});
    check(Matrix<long>{{5, -7}, {-7, 8}});
    check(Matrix<long>{{0, 1, 2, 3}, {1, 0, 4, 5}, {2, 4, 0, 6}, {3, 5, 6, 0}});

    // 合成数を法としても、辺の重みに逆元は不要。
    for (int mask = 0; mask < 64; ++mask) {
        Matrix<StaticModInt<6>> a(4, 4);
        int bit = 0;
        for (int i = 0; i < 4; ++i)
            for (int j = i + 1; j < 4; ++j) a[i][j] = a[j][i] = (mask >> bit++) & 1 ? 2 : 3;
        check(a);
    }

    std::mt19937 rng(317);
    for (int n = 2; n <= 14; ++n) {
        for (int trial = 0; trial < 40; ++trial) {
            Matrix<mint> a(n, n);
            for (int i = 0; i < n; ++i)
                for (int j = i; j < n; ++j) {
                    if (trial % 2 && rng() % 3) continue;
                    a[i][j] = a[j][i] = rng();
                }
            check(a);
        }
    }

    // a[i][j] = x[i] x[j] なら、どのマッチングも重みは全 x の積。
    int n = 24;
    std::vector<mint> x(n);
    Matrix<mint> a(n, n);
    mint expected = 1;
    for (int i = 0; i < n; ++i) {
        x[i] = rng() % (mint::mod() - 1) + 1;
        expected *= x[i];
        if (i % 2) expected *= i;
        for (int j = 0; j < i; ++j) a[i][j] = a[j][i] = x[i] * x[j];
    }
    assert(hafnian(a) == expected);
}
