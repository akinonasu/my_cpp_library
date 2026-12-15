#pragma once
#include <bit>
#include <cassert>
#include <vector>
#include "../combination.hpp"
#include "../convolution/convolution.hpp"
#include "../modint.hpp"

// y[i] = f(i) (0 <= i < n) から次数 n 未満の多項式の f(c), ..., f(c+m-1) を返す。空の y は零多項式。
// 法は 998244353。y の要素と c は int, long または同じ法の ModInt。m >= 0、n+m-1 <= 2^23。
// 時間 O((n+m) log(n+m+2))、追加空間 O(n+m)。
template <class T = int, class U = long>
std::vector<T> shift_of_sampling_points(const std::vector<T>& y, U c, int m) {
    assert(m >= 0 && y.size() + m <= (1 << 23) + 1);
    auto value = []<class V>(V v) -> mint {
        if constexpr (requires { v.val(); }) {
            assert(V::mod() == mint::mod());
            return v.val();
        } else
            return v;
    };
    int n = int(y.size());
    if (!n || !m) return std::vector<T>(m);
    if (n == 1) return std::vector<T>(m, T(value(y[0]).val()));
    mint start = value(c);

    // ラグランジュ補間の各項を w[i] / (x-i) と共通因子 ∏(x-i) に分ける。
    int len = n + m - 1, size = int(std::bit_ceil(unsigned(len)));
    std::vector<int> w(size), kernel(size);
    Combination<mint> comb(n);
    for (int i = 0; i < n; ++i) {
        mint a = value(y[i]) * comb.inv_fact(i) * comb.inv_fact(n - 1 - i);
        w[i] = int(((n - 1 - i) & 1 ? -a : a).val());
    }

    // 分母の列 c-n+1, ..., c+m-1 の逆数を除算 1 回で一括計算する。
    // 0 を含む窓の答えは元の標本値なので、積では 0 を 1 とみなしてよい。
    auto factor = [&](int i) {
        mint d = start - (n - 1) + i;
        return d == 0 ? mint(1) : d;
    };
    std::vector<mint> pref(len + 1, 1), scale(m);
    for (int i = 0; i < len; ++i) pref[i + 1] = pref[i] * factor(i);
    mint inv = pref[len].inv();
    for (int i = len - 1; i >= 0; --i) {
        kernel[i] = int((pref[i] * inv).val());
        inv *= factor(i);
        if (i < m) scale[i] = pref[i + n] * inv; // 窓 [i,i+n) の積
    }

    // 巡回畳み込みで折り返す項は添字 n-1 未満にしか来ない。
    ntt(w);
    ntt(kernel);
    for (int i = 0; i < size; ++i) w[i] = int(long(w[i]) * kernel[i] % mint::mod());
    ntt(w, true);
    std::vector<T> ans(m);
    for (int i = 0; i < m; ++i) {
        int x = int((start + i).val());
        ans[i] = T((x < n ? value(y[x]) : scale[i] * w[n - 1 + i]).val());
    }
    return ans;
}
