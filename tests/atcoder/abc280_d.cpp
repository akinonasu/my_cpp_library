#include "math/prime.hpp"

#include <algorithm>
#include <iostream>

int main() {
    long k;
    std::cin >> k;

    long ans = 0;
    for (auto [p, e] : prime::factorize(k)) {
        // 階乗に含まれる p の個数は p の倍数でだけ増える。p の高いべきも重ねて数える。
        long n = 0;
        while (e > 0) {
            n += p;
            for (long x = n; x % p == 0; x /= p) --e;
        }
        // すべての素因数について必要な指数を満たす最小の n を求める。
        ans = std::max(ans, n);
    }
    std::cout << ans << '\n';
}
