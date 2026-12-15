#include "math/ext_gcd.hpp"

#include <algorithm>
#include <iostream>
#include <limits>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        long x, y, p, q;
        std::cin >> x >> y >> p >> q;
        constexpr long inf = std::numeric_limits<long>::max() / 4;
        long ans = inf;
        auto check = [&](long train, long awake) {
            // 周期が互いに素でなくてもよい。解があるときだけ最小非負解を採用する。
            long time = crt({train, awake}, {2 * (x + y), p + q}).first;
            if (time != -1) ans = std::min(ans, time);
        };

        // 2 つの区間が重なり始めるのは、電車が到着する瞬間か目を覚ます瞬間。
        for (long j = p; j < p + q; ++j) check(x, j);
        for (long i = x; i < x + y; ++i) check(i, p);

        if (ans == inf) std::cout << "infinity\n";
        else std::cout << ans << '\n';
    }
}
