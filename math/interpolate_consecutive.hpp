#pragma once
#include <cassert>
#include <limits>
#include <type_traits>
#include <vector>

// y[i] = f(i) (0 <= i < n) から次数 n 未満の多項式の f(x) を求める。空なら 0。
// n は int に収まり、T は (n-1)! が可逆な可換環（素数法 p の ModInt なら n <= p）。
// T の演算が正確であること。整数型の切り捨て除算は不可。
// 加減乗算 O(n)、除算は高々 1 回。追加空間 O(n)。
template <class T>
T interpolate_consecutive(const std::vector<T>& y, std::type_identity_t<T> x) {
    assert(y.size() <= std::numeric_limits<int>::max());
    int n = int(y.size());
    if (n == 0) return T(0);
    if (n == 1) return y[0];

    std::vector<T> pref(n), inv_fact(n);
    pref[0] = T(1);
    T fact = 1;
    for (int i = 1; i < n; ++i) {
        pref[i] = pref[i - 1] * (x - T(i - 1));
        fact *= T(i);
    }
    inv_fact[n - 1] = T(1) / fact;
    for (int i = n - 1; i > 0; --i) inv_fact[i - 1] = inv_fact[i] * T(i);

    // ラグランジュ基底の分子は j != i の (x-j) の積、分母は (-1)^(n-1-i) i! (n-1-i)!。
    T ans = 0, suf = 1;
    for (int i = n - 1; i >= 0; --i) {
        T term = y[i] * pref[i] * suf * inv_fact[i] * inv_fact[n - 1 - i];
        if ((n - 1 - i) & 1) ans -= term;
        else ans += term;
        suf *= x - T(i);
    }
    return ans;
}
