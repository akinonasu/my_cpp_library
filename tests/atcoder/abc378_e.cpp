#include "algorithm/inversion_num.hpp"
#include "algorithm/prefix_sums.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long m;
    std::cin >> n >> m;
    std::vector<long> a(n);
    for (long& x : a) std::cin >> x;
    auto p = prefix_sums(a);
    for (long& x : p) x %= m;
    // (p[j]-p[i]) mod m = p[j]-p[i] + m * (p[i]>p[j])。
    // 差の総和は各 p[j] の係数を集計し、補正は転倒数でまとめる。
    long ans = m * inversion_number(p);
    for (int j = 0; j <= n; ++j) ans += (2L * j - n) * p[j];
    std::cout << ans << '\n';
}
