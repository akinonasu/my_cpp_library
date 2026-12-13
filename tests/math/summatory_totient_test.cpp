#include <cassert>
#include <cstdint>
#include <numeric>
#include <vector>
#include "math/prime/summatory_totient.hpp"

int main() {
    assert(summatory_totient(0) == 0);
    long count = 0;
    for (int i = 1; i <= 500; ++i) {
        for (int j = 1; j <= i; ++j) count += std::gcd(i, j) == 1;
        assert(summatory_totient(i) == count);
    }

    // 素数の倍数を順に更新する篩と比較。平方数・立方数の前後も含めて調べる。
    constexpr int n = 1000000;
    std::vector<int> phi(n + 1);
    std::iota(phi.begin(), phi.end(), 0);
    for (int p = 2; p <= n; ++p)
        if (phi[p] == p)
            for (int i = p; i <= n; i += p) phi[i] -= phi[i] / p;
    long sum = 0;
    for (int i = 1; i <= n; ++i) {
        sum += phi[i];
        if (i <= 10000 || i % 3571 == 0 || i >= n - 1) assert(summatory_totient(i) == sum);
    }
    // 結果が unsigned long も超える。
    assert(summatory_totient(10000000000L) == __int128_t(30396355092L) * 1000000000 + 886216366);
}
