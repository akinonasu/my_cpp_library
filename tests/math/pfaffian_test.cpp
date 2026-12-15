#include "math/modint.hpp"
#include "math/pfaffian.hpp"

#include <bit>
#include <cassert>
#include <random>

// 完全マッチングを列挙する。最小の頂点の相手を昇順に選ぶと、符号は正負交互になる。
template <class T>
T brute(const Matrix<T>& a, unsigned mask) {
    if (!mask) return T(1);
    int i = std::countr_zero(mask);
    mask &= mask - 1;
    T sum = 0, sign = 1;
    for (unsigned s = mask; s; s &= s - 1) {
        int j = std::countr_zero(s);
        sum += sign * a[i][j] * brute(a, mask ^ (1u << j));
        sign = -sign;
    }
    return sum;
}

template <class T>
void check(const Matrix<T>& a) {
    T x = pfaffian(a);
    assert(x == brute(a, (1u << a.height()) - 1));
    assert(x * x == a.det());
}

int main() {
    using M = Matrix<mint>;
    check(M{});
    check(M{{0}});
    check(M{{0, -7}, {7, 0}});
    check(M{{0, 0, 2, 0}, {0, 0, 0, 3}, {-2, 0, 0, 0}, {0, -3, 0, 0}});
    check(M{{0, 1, 1, 0}, {-1, 0, 0, 1}, {-1, 0, 0, 1}, {0, -1, -1, 0}});

    // 標数 2 でも割り算が 0 除算にならないことを全 4 次交代行列で確認する。
    for (int mask = 0; mask < 64; ++mask) {
        Matrix<StaticModInt<2>> a(4, 4);
        int bit = 0;
        for (int i = 0; i < 4; ++i)
            for (int j = i + 1; j < 4; ++j) a[i][j] = a[j][i] = (mask >> bit++) & 1;
        check(a);
    }

    std::mt19937 rng(4243);
    for (int n = 2; n <= 10; ++n) {
        for (int trial = 0; trial < 120; ++trial) {
            M a(n, n);
            for (int i = 0; i < n; ++i)
                for (int j = i + 1; j < n; ++j) {
                    if (trial % 2 && rng() % 3) continue;
                    a[i][j] = rng();
                    a[j][i] = -a[i][j];
                }
            check(a);
        }
    }
}
