#include "math/count_squarefrees.hpp"

#include <cassert>
#include <vector>

int main() {
    constexpr int limit = 1'000'000;
    // 平方数の倍数を直接消し、小さい全入力と平方数の前後を確認する。
    std::vector<int> prefix(limit + 1, 1);
    prefix[0] = 0;
    for (int d = 2; d * d <= limit; ++d)
        for (int k = d * d; k <= limit; k += d * d) prefix[k] = 0;
    for (int k = 1; k <= limit; ++k) prefix[k] += prefix[k - 1];
    for (int n = 0; n <= 10000; ++n) assert(count_squarefrees(n) == prefix[n]);
    for (int d = 1; d * d <= limit; ++d)
        for (int n = d * d - 1; n <= d * d + 1 && n <= limit; ++n)
            assert(count_squarefrees(n) == prefix[n]);

    // 線形篩とは別に各素因数で符号を反転し、商をまとめない和と比較する。
    std::vector<int> mu(limit + 1, 1);
    for (int p = 2; p <= limit; ++p) {
        if (mu[p] != 1) continue;
        for (int k = p; k <= limit; k += p) mu[k] *= -p;
        if (long(p) * p <= limit)
            for (int k = p * p; k <= limit; k += p * p) mu[k] = 0;
    }
    for (long n : {9'999'999'999L, 10'000'000'000L, 10'000'000'001L, 999'999'999'999L, 1'000'000'000'000L}) {
        long expected = 0;
        for (int d = 1; long(d) * d <= n; ++d) expected += (mu[d] / d) * (n / (long(d) * d));
        assert(count_squarefrees(n) == expected);
    }
}
