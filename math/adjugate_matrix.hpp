#pragma once
#include <cassert>
#include <vector>
#include "matrix.hpp"

// n 次正方行列の余因子行列。成分 (i, j) は元の (j, i) の余因子。0 次なら空、1 次なら常に [1]。
// T は素数法の ModInt など、厳密に除算できる体。時間 O(n^3)、追加空間 O(n^2)。
template <class T>
Matrix<T> adjugate_matrix(const Matrix<T>& a) {
    int n = a.height();
    assert(n == a.width());
    T d = a.det();
    if (d != T(0)) {
        auto ans = a.inverse().second;
        for (int i = 0; i < n; ++i)
            for (auto& v : ans[i]) v *= d;
        return ans;
    }

    // 階数が n-2 以下なら、すべての n-1 次小行列式が 0。
    std::vector<T> zero(n, T(0));
    auto kernel = a.solve_all(zero).basis;
    if (kernel.size() > 1) return Matrix<T>(n, n);

    // 階数 n-1 なら adj(A) の各列は A の核、各行は転置の核に属すので adj(A) = c x y^T。
    Matrix<T> at(n, n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) at[j][i] = a[i][j];
    const auto& x = kernel[0];
    auto left = at.solve_all(zero).basis;
    const auto& y = left[0];
    int p = 0, q = 0;
    while (x[p] == T(0)) ++p;
    while (y[q] == T(0)) ++q;

    // A の (q, p) に 1 を足すと行列式が adj(A)[p][q] だけ増える。元の行列式は 0。
    at[p][q] += T(1);
    T c = at.det() / (x[p] * y[q]);
    Matrix<T> ans(n, n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) ans[i][j] = c * x[i] * y[j];
    return ans;
}
