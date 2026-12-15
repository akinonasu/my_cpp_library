#pragma once
#include <algorithm>
#include <cassert>
#include <vector>
#include "modint.hpp"
#include "polynomial/shift_of_sampling_points.hpp"

// n! を p = 998244353 で割った余り。n >= 0。0! = 1、n >= p なら 0。
// B = 4096、K = floor(p / (2B))。初めて表が必要なときだけ O((B+K) log(B+K)) 時間・O(B+K) 空間。
// 以降は各回 O(B + log p) 時間・追加空間 O(1)。表には (iB)! を K+1 個だけ保持する。
inline mint large_factorial(long n) {
    assert(n >= 0);
    constexpr int p = mint::mod(), block = 1 << 12;
    if (n >= p) return 0;
    int m = std::min(int(n), p - 1 - int(n));

    mint ans = 1;
    if (m >= block) {
        static const auto fact = [] {
            // f_d(x) = (Bx+1)...(Bx+d) の x = 0,...,d での値を持つ。
            // f_{2d}(x) = f_d(x) f_d(x+d/B) なので、標本点をずらすだけで倍にできる。
            std::vector<mint> y = {1, block + 1};
            mint inv_block = mint(block).inv();
            for (int d = 1; d < block; d *= 2) {
                auto right = shift_of_sampling_points(y, d * inv_block, 2 * d + 1);
                auto extra = shift_of_sampling_points(y, d + 1, d);
                y.insert(y.end(), extra.begin(), extra.end());
                for (int i = 0; i <= 2 * d; ++i) y[i] *= right[i];
            }
            std::vector<mint> pref = {1};
            for (mint v : shift_of_sampling_points(y, 0, p / 2 / block)) pref.push_back(pref.back() * v);
            return pref;
        }();
        ans = fact[m / block];
    }
    // 2 項の積は long に収まるので、ans に掛ける回数を半分にする。
    int i = m / block * block + 1;
    for (; i < m; i += 2) ans *= long(i) * (i + 1);
    if (i == m) ans *= i;

    // ウィルソンの定理より n! (p-1-n)! = (-1)^(n+1)。
    if (m == n) return ans;
    return (n % 2 ? ans : -ans).inv();
}
