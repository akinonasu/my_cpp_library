#include "algorithm/prefix_sums.hpp"
#include "math/choose2.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    int m = *std::max_element(a.begin(), a.end());
    std::vector<int> freq(m + 1);
    for (int x : a) ++freq[x];
    auto p = prefix_sums(freq);
    long ans = 0;
    for (int x = 1; x <= m; ++x) {
        long f = freq[x];
        if (f == 0) continue;
        // 同じ値の組は商 1。異なる値 y>x は、商が q となる区間ごとに集計。
        ans += choose2(f);
        for (int lo = x, q = 1; lo <= m; lo += x, ++q) {
            int l = std::max(x + 1, lo), r = std::min(m + 1, lo + x);
            ans += q * f * (p[r] - p[l]);
        }
    }
    std::cout << ans << '\n';
}
