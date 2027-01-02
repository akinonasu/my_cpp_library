#include "math/prime.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i) std::cin >> p[i];

    auto mu = PrimeSieve(n).mobius_table();
    std::vector<std::vector<int>> divisors(n + 1);
    for (int e = 2; e <= n; ++e) {
        if (mu[e] == 0) continue;
        for (int x = e; x <= n; x += e) divisors[x].push_back(e);
    }

    // gcd > 1 の指示関数は、共通の約数 d > 1 に対する -mu[d] の和。
    // 添字側の d を固定し、値側の e についても同じ包除を行う。
    std::vector<int> count(n + 1), stamp(n + 1);
    long ans = 0;
    for (int d = 2; d <= n; ++d) {
        if (mu[d] == 0) continue;
        for (int j = d; j <= n; j += d) {
            for (int e : divisors[p[j]]) {
                if (stamp[e] != d) {
                    stamp[e] = d;
                    count[e] = 0;
                }
                // 今の j 自身とのペアも含むので、先に個数を増やす。
                ++count[e];
                ans += long(mu[d] * mu[e]) * count[e];
            }
        }
    }
    std::cout << ans << '\n';
}
