#include "math/adjugate_matrix.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

// 行列式の順列展開で、各項から a[i][p[i]] の因子を抜くと (i, p[i]) の余因子に寄与する。
template <class T>
void check(const Matrix<T>& a) {
    int n = a.height();
    Matrix<T> expected(n, n);
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 0);
    do {
        T sign = 1;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < i; ++j)
                if (p[j] > p[i]) sign = -sign;
        for (int i = 0; i < n; ++i) {
            T term = sign;
            for (int j = 0; j < n; ++j)
                if (j != i) term *= a[j][p[j]];
            expected[p[i]][i] += term;
        }
    } while (std::next_permutation(p.begin(), p.end()));

    auto got = adjugate_matrix(a);
    assert(got.height() == n && got.width() == n);
    for (int i = 0; i < n; ++i) assert(got[i] == expected[i]);
}

int main() {
    using M = Matrix<mint>;
    check(M{});
    check(M{{0}});
    check(M{{7}});
    check(M{{0, 1}, {2, 3}});
    check(M{{1, 2}, {3, 6}});
    check(M{{0, 2, 0}, {0, 0, 3}, {0, 0, 0}});
    check(M{{1, 2, 3}, {2, 4, 6}, {3, 6, 9}});

    // 2 元体上の 3 次行列を全列挙する。
    for (int mask = 0; mask < 512; ++mask) {
        Matrix<StaticModInt<2>> a(3, 3);
        for (int k = 0; k < 9; ++k) a[k / 3][k % 3] = (mask >> k) & 1;
        check(a);
    }

    std::mt19937 rng(422);
    for (int n = 2; n <= 6; ++n) {
        for (int trial = 0; trial < 100; ++trial) {
            M a(n, n);
            for (int i = 0; i < n; ++i)
                for (auto& v : a[i]) v = rng();
            if (trial & 1) a[n - 1] = a[0];
            if (trial & 2)
                for (int i = 0; i < n; ++i) a[i][0] = a[i][1];
            check(a);
        }
    }
}
