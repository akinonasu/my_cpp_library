#include "math/prime.hpp"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <unordered_map>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<long> a(n);
    for (long& x : a) std::cin >> x;
    long mn = *std::min_element(a.begin(), a.end());
    std::unordered_map<long, long> g;
    // 候補は何らかの A_i の約数。d の倍数すべての GCD を疎に集計する。
    for (long x : a) {
        for (long d : prime::divisors(x)) {
            if (d > mn) break;
            g[d] = std::gcd(g[d], x);
        }
    }
    // g[d]==d なら GCD で d を作れ、d<=min(A) なので残りは min で消せる。
    int ans = 0;
    for (auto [d, v] : g) ans += d == v;
    std::cout << ans << '\n';
}
