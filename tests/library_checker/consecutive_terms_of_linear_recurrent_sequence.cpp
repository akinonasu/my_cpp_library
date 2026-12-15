#include "math/polynomial/linear_recurrence_range.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int d, m;
    long k;
    std::cin >> d >> k >> m;
    std::vector<int> a(d), c(d);
    for (int& x : a) std::cin >> x;
    for (int& x : c) std::cin >> x;
    auto ans = linear_recurrence_range(a, c, k, m);
    for (int i = 0; i < m; ++i) std::cout << ans[i] << (i + 1 == m ? '\n' : ' ');
}
