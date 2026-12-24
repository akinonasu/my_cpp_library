#include "algorithm/monotone_prefix.hpp"
#include "algorithm/prefix_sums.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    long p;
    std::cin >> n >> m >> p;
    std::vector<long> a(n), b(m);
    for (long& x : a) std::cin >> x;
    for (long& x : b) std::cin >> x;
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    auto prefix = prefix_sums(b);

    long answer = 0;
    auto below_cap = [&](int i, int j) { return a[i] + b[j] < p; };
    for_each_monotone_prefix(n, m, below_cap, [&](int i, int k) {
        // 先頭 k 品は a[i]+b[j]、残りは一律 p。
        answer += a[i] * k + prefix[k] + p * (m - k);
    });
    std::cout << answer << '\n';
}
