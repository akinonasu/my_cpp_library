#pragma once
#include <bit>
#include <cassert>
#include <utility>

// {r^n, Σ_{0 <= i < n} r^i} を返す。n >= 0、n = 0 なら {1, 0}。
// T は 0, 1 と途中の加算・乗算を表せること。除算せず、合成数を法とする ModInt でも使える。
// 加算・乗算の回数は O(log(n+1))、追加空間 O(1)。
template <class T>
constexpr std::pair<T, T> geometric_power_sum(T r, long n) {
    assert(n >= 0);
    T power(1), sum(0);
    for (int i = int(std::bit_width(static_cast<unsigned long>(n))) - 1; i >= 0; --i) {
        // 読み終えた上位ビットが k なら、まず k 項を 2 組つなぎ、次のビットが 1 なら 1 項足す。
        sum = sum + power * sum;
        power = power * power;
        if ((n >> i) & 1) {
            sum = sum + power;
            power = power * r;
        }
    }
    return {power, sum};
}
