#pragma once
#include <cassert>
#include <vector>
#include "kth_root_integer.hpp"

// f(1) = 1、素数 p で f(p) = a + b*p の乗法的関数の Σ_{1<=i<=n} f(i) を返す。
// 0 <= n <= 10^11、n = 0 なら 0。prime_power(p, e) は e >= 2 で f(p^e) を返す。
// 途中の値は T に収まること。演算・prime_power が O(1) なら時間 O(n^(3/4)/log(n+2)+1)、追加空間 O(√n+1)。
template <class T, class F>
T sum_of_multiplicative_function(long n, T a, T b, F prime_power) {
    assert(0 <= n && n <= 100'000'000'000L);
    if (n == 0) return T(0);
    int s = int(kth_root_integer(n)), m = int(n / (s + 1)), size = s + m;
    // 異なる商を昇順に 1 から番号付けする。小さい商 x は x、大きい商 n/k は size+1-k。
    auto index = [&](long k) { return k <= m ? size + 1 - int(k) : int(n / k); };
    // p² 以上である最初の商の添字。
    auto first = [&](int p) {
        long square = long(p) * p;
        return square <= s ? int(square) : size + 1 - int(n / square);
    };

    // x >= p² の商を降順に走査し、x と floor(x/p) の添字を渡す。
    // 小さい商は floor(x/p) ごとにまとめて除算を省く。
    auto each = [&](int p, int lo, auto update) {
        int i = size;
        for (long k = p; i > s && i >= lo; k += p, --i) update(i, index(k));
        for (int j = s / p; j >= p; --j) {
            for (; i >= j * p; --i) update(i, j);
        }
    };

    // 各商 x について [2, x] の個数と b 倍した和から、最小素因数ごとに合成数を除く。
    std::vector<long> count(size + 1);
    std::vector<T> sum(size + 1);
    for (int i = 1; i <= size; ++i) {
        long x = i <= s ? i : n / (size + 1 - i);
        count[i] = x - 1;
        // T 上で 2 が可逆でない場合も、x(x+1)/2 の偶数側を先に割ればよい。
        sum[i] = (x % 2 == 0 ? b * T(x / 2) * T(x + 1) : b * T(x) * T((x + 1) / 2)) - b;
    }
    for (int p = 2; p <= s; ++p) {
        if (count[p] == count[p - 1]) continue;
        long c = count[p - 1];
        T t = sum[p - 1], factor = T(p);
        each(p, first(p), [&](int i, int j) {
            count[i] -= count[j] - c;
            sum[i] -= factor * (sum[j] - t);
        });
    }
    for (int i = 1; i <= size; ++i) sum[i] += a * T(count[i]);

    // 素数だけの和に、最小素因数が大きい順に合成数の寄与を戻す。
    // p^e * r (r の素因数は全て p より大きい) と、素数冪 p^(e+1) を分けて数える。
    std::vector<T> power;
    for (int p = s; p >= 2; --p) {
        if (count[p] == count[p - 1]) continue;
        power = {T(1), a + b * T(p)};
        for (long q = p; q <= n / p; q *= p) power.push_back(prime_power(p, int(power.size())));
        int lo = first(p);
        T prefix = sum[p];
        each(p, lo, [&](int i, int j) {
            sum[i] += power[1] * (sum[j] - prefix) + power[2];
            for (int e = 2; j >= lo; ++e) {
                j = j <= s ? j / p : index(long(size + 1 - j) * p);
                sum[i] += power[e] * (sum[j] - prefix) + power[e + 1];
            }
        });
    }
    return sum[size] + T(1);
}
