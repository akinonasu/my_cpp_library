#pragma once
#include <cassert>
#include <utility>
#include "matrix.hpp"

// n 次交代行列（対角成分が 0、a[j][i] = -a[i][j]）のパフィアン。0 次なら 1、奇数次なら 0。
// T は素数法の ModInt など、厳密に除算できる体。時間 O(n^3)、追加空間 O(n^2)。
template <class T>
T pfaffian(const Matrix<T>& a) {
    int n = a.height();
    assert(n == a.width());
    if (n % 2) return T(0);
    Matrix<T> b = a;
    T ans = 1;
    for (int k = 0; k < n; k += 2) {
        int p = k + 1;
        while (p < n && b[k][p] == T(0)) ++p;
        if (p == n) return T(0);
        if (p != k + 1) {
            // 行と列を同時に入れ替えると符号が反転する。
            std::swap(b[k + 1], b[p]);
            for (int i = k; i < n; ++i) std::swap(b[i][k + 1], b[i][p]);
            ans = -ans;
        }

        // 先頭の 2 行・列で残りを消去し、2 次ブロックのパフィアンを取り出す。
        ans *= b[k][k + 1];
        T inv = T(1) / b[k][k + 1];
        for (int i = k + 2; i < n; ++i) {
            T x = b[k][i] * inv, y = b[k + 1][i] * inv;
            if (x == T(0) && y == T(0)) continue;
            for (int j = i + 1; j < n; ++j) {
                b[i][j] += y * b[k][j] - x * b[k + 1][j];
                b[j][i] = -b[i][j];
            }
        }
    }
    return ans;
}
