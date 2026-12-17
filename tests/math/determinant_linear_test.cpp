#include "math/determinant_linear.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

// 小さい体では全点で一致しても係数が異なり得るため、順列展開で直接係数を求める。
template <class T>
std::vector<T> brute(const Matrix<T>& a, const Matrix<T>& b) {
    int n = a.height();
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 0);
    std::vector<T> ans(n + 1);
    do {
        std::vector<T> term(n + 1);
        term[0] = 1;
        for (int i = 0; i < n; ++i) {
            for (int k = i + 1; k > 0; --k) term[k] = term[k] * a[i][p[i]] + term[k - 1] * b[i][p[i]];
            term[0] *= a[i][p[i]];
        }
        int inv = 0;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < i; ++j) inv += p[j] > p[i];
        for (int k = 0; k <= n; ++k) ans[k] += inv % 2 ? -term[k] : term[k];
    } while (std::next_permutation(p.begin(), p.end()));
    return ans;
}

template <class T>
void check_random() {
    std::mt19937 rng(323);
    for (int n = 1; n <= 5; ++n) {
        for (int trial = 0; trial < 100; ++trial) {
            Matrix<T> a(n, n), b(n, n);
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    a[i][j] = rng();
                    b[i][j] = trial % 4 == 0 && j <= i ? 0 : rng();
                }
            }
            if (n >= 2 && trial % 4 == 1) b[n - 1] = b[0];
            if (n >= 2 && trial % 4 == 2) {
                a[1] = a[0];
                b[1] = b[0];
            }
            assert(determinant_linear(a, b) == brute(a, b));
        }
    }
}

int main() {
    using M = Matrix<mint>;
    using P = std::vector<mint>;
    assert(determinant_linear(M{}, M{}) == P{1});
    assert(determinant_linear(M{{3}}, M{{-2}}) == P({3, -2}));
    assert(determinant_linear(M{{0}}, M{{0}}) == P({0, 0}));
    assert(determinant_linear(M{{2, 0}, {0, 3}}, M{{0, 5}, {7, 0}}) == P({6, 0, -35}));
    assert(determinant_linear(M{{2, 0}, {0, 0}}, M{{0, 0}, {0, 3}}) == P({0, 6, 0}));
    // 同じ行を繰り返し x 倍する例と、全ての列が比例する例。
    assert(determinant_linear(M::identity(3), M{{0, 1, 0}, {0, 0, 1}, {0, 0, 0}}) == P({1, 0, 0, 0}));
    assert(determinant_linear(M{{1, 2}, {2, 4}}, M{{2, 4}, {3, 6}}) == P({0, 0, 0}));
    // 2 元体上で x(x + 1) は全点で値が 0 だが、零多項式ではない。
    using F = StaticModInt<2>;
    assert(determinant_linear(Matrix<F>{{0, 0}, {0, 1}}, Matrix<F>::identity(2)) == std::vector<F>({0, 1, 1}));
    check_random<F>();
    check_random<StaticModInt<3>>();
    check_random<mint>();
}
