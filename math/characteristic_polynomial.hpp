#pragma once
#include <cassert>
#include <utility>
#include <vector>
#include "matrix.hpp"

// n 次正方行列 A の特性多項式 det(xI - A) を定数項から順に返す。0 次では {1}。
// T は素数法の ModInt など、厳密に除算できる体。時間 O(n^3)、追加空間 O(n^2)。
template <class T>
std::vector<T> characteristic_polynomial(const Matrix<T>& a) {
    int n = a.height();
    assert(n == a.width());
    Matrix<T> h = a;

    // 行操作と逆の列操作を組にして、相似変換で上 Hessenberg 行列にする。
    for (int j = 0; j + 2 < n; ++j) {
        int p = j + 1;
        while (p < n && h[p][j] == T(0)) ++p;
        if (p == n) continue;
        if (p != j + 1) {
            std::swap(h[p], h[j + 1]);
            for (int i = 0; i < n; ++i) std::swap(h[i][p], h[i][j + 1]);
        }
        T inv = T(1) / h[j + 1][j];
        for (int i = j + 2; i < n; ++i) {
            if (h[i][j] == T(0)) continue;
            T c = h[i][j] * inv;
            for (int k = j; k < n; ++k) h[i][k] -= c * h[j + 1][k];
            for (int k = 0; k < n; ++k) h[k][j + 1] += c * h[k][i];
        }
    }

    // f[k] は左上 k 次の特性多項式。最後の列で余因子展開し、副対角成分の積を使い回す。
    std::vector<std::vector<T>> f(n + 1);
    f[0] = {T(1)};
    for (int k = 0; k < n; ++k) {
        f[k + 1].assign(k + 2, T(0));
        for (int j = 0; j <= k; ++j) {
            f[k + 1][j + 1] += f[k][j];
            f[k + 1][j] -= h[k][k] * f[k][j];
        }
        T prod = T(1);
        for (int i = k - 1; i >= 0; --i) {
            prod *= h[i + 1][i];
            if (prod == T(0)) break;
            T c = prod * h[i][k];
            for (int j = 0; j <= i; ++j) f[k + 1][j] -= c * f[i][j];
        }
    }
    return std::move(f[n]);
}
