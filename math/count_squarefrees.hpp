#pragma once
#include <algorithm>
#include <cassert>
#include <vector>
#include "kth_root_integer.hpp"
#include "prime.hpp"

// [1, n] の無平方数（2 以上の整数の平方で割り切れない数）の個数。n = 0 なら 0。
// 0 <= n <= 10^18。時間・追加空間 O(n^(2/5)+1)。上限での前計算は約 66 MB。
inline long count_squarefrees(long n) {
    assert(0 <= n && n <= 1'000'000'000'000'000'000L);
    if (n == 0) return 0;

    // Σ μ(d) floor(n/d²) のうち d <= limit を直接足し、表を M(d) = Σ_{k<=d} μ(k) に変える。
    int count = std::min(int(kth_root_integer(n)), 4 * int(kth_root_integer(n, 5)));
    int limit = int(kth_root_integer(n / count));
    auto small = PrimeSieve(limit).mobius_table();
    long ans = 0;
    for (int d = 1; d <= limit; ++d) {
        if (small[d] != 0) ans += small[d] * (n / (long(d) * d));
        small[d] += small[d - 1];
    }

    // d > limit では i <= n/d² ごとにまとめると、i < count で x = floor(√(n/i)) までの和になる。
    std::vector<int> large(count);
    for (int i = count - 1; i >= 1; --i) {
        int x = int(kth_root_integer(n / i));
        int h = int(kth_root_integer(x));
        // Σ_{jk<=x} μ(k) = 1 から j >= 2 の分を引いて M(x) を得る。
        // j > h は k <= h ごとに一括。x/j が表を超えたら floor(√(n/(ij²))) の計算結果を使う。
        long sum = 1;
        for (int j = 1; j <= h; ++j) {
            int q = x / j;
            sum -= long(small[j] - small[j - 1]) * (q - h);
            if (j >= 2) sum -= q <= limit ? small[q] : large[i * j * j];
        }
        large[i] = int(sum);
        ans += sum - small[limit];
    }
    return ans;
}
