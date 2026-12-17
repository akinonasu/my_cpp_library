#pragma once
#include <cassert>
#include <utility>
#include <vector>
#include "characteristic_polynomial.hpp"
#include "matrix.hpp"

// 同じ n 次の正方行列 A, B から det(A + xB) の係数を定数項から n+1 個返す。0 次は {1}。
// T は素数法の ModInt など、厳密に除算できる体。A, B がともに特異でもよい。
// 乱数や補間を使わず、時間 O(n^3)、追加空間 O(n^2)。
template <class T>
std::vector<T> determinant_linear(const Matrix<T>& a, const Matrix<T>& b) {
    int n = a.height();
    assert(a.width() == n && b.height() == n && b.width() == n);
    Matrix<T> u = a, v = b;
    T scale = T(1);
    int shift = 0;
    std::vector<T> ans(n + 1, T(0));

    // scale * det(U + xV) = x^shift * det(A + xB) を保ち、V の左上 i 次を単位行列にする。
    auto eliminate = [&](int row, int pivot) {
        T c = v[row][pivot];
        if (c == T(0)) return;
        for (int j = 0; j < n; ++j) u[row][j] -= c * u[pivot][j];
        for (int j = pivot; j < n; ++j) v[row][j] -= c * v[pivot][j];
    };
    for (int i = 0; i < n;) {
        for (int j = 0; j < i; ++j) eliminate(i, j);
        int p = i;
        while (p < n && v[i][p] == T(0)) ++p;
        if (p == n) {
            // V のこの行が 0 なら、行全体を x 倍しても各成分は高々 1 次。
            // 左辺は高々 n 次なので、n 回を超えたら零多項式と確定する。
            if (++shift > n) return ans;
            std::swap(u[i], v[i]);
            continue;
        }
        if (p != i) {
            for (int j = 0; j < n; ++j) {
                std::swap(u[j][i], u[j][p]);
                std::swap(v[j][i], v[j][p]);
            }
            scale = -scale;
        }
        scale *= v[i][i];
        T inv = T(1) / v[i][i];
        for (auto& x : u[i]) x *= inv;
        for (auto& x : v[i]) x *= inv;
        for (int j = 0; j < i; ++j) eliminate(j, i);
        ++i;
    }

    // V = I なので、-U の特性多項式から余分な x^shift を取り除く。
    for (int i = 0; i < n; ++i)
        for (auto& x : u[i]) x = -x;
    auto poly = characteristic_polynomial(u);
    for (int i = shift; i <= n; ++i) ans[i - shift] = scale * poly[i];
    return ans;
}
