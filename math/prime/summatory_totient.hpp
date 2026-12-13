#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>
#include "../power/kth_root_integer.hpp"
#include "prime.hpp"

// 1 <= i <= n のオイラー関数 φ(i) の総和。φ(1) = 1、n = 0 なら 0。
// 0 <= n <= 10^12。時間・追加空間 O(n^(2/3)+1)。上限では前計算に約 240 MB 必要。
inline __int128_t summatory_totient(long n) {
    assert(0 <= n && n <= 1'000'000'000'000L);
    if (n == 0) return 0;
    int c = int(kth_root_integer(n, 3));
    int limit = std::max(int(kth_root_integer(n)), c * c / 5);
    auto phi = PrimeSieve(limit).totient_table();
    std::vector<long> small(limit + 1);
    for (int i = 1; i <= limit; ++i) small[i] = small[i - 1] + phi[i];

    // S(x) = Σ_{d<=x} φ(d)。大きい商 x = floor(n/i) では large[i] に S(x) を記録する。
    int count = int(n / (limit + 1));
    if (count == 0) return small[n];
    std::vector<__int128_t> large(count + 1);
    for (int i = count; i > 0; --i) {
        long x = n / i;
        int h = int(kth_root_integer(x));
        __int128_t sum = __int128_t(x) * (x + 1) / 2;
        // Σ_{kd<=x} φ(d) = x(x+1)/2 から k >= 2 の分を引く。
        // 2 <= k <= h は S(x/k)、k > h は d <= h ごとに k の個数をまとめる。
        for (int j = 1; j <= h; ++j) {
            long q = x / j;
            sum -= __int128_t(phi[j]) * (q - h);
            if (j >= 2) sum -= q <= limit ? small[q] : large[long(i) * j];
        }
        large[i] = sum;
    }
    return large[1];
}
