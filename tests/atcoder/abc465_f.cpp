#include "algorithm/cumulative_sum_nd.hpp"

#include <algorithm>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // 先頭の 0 も含め、ID の各桁を独立した軸とみなす。
    auto digits = [](const std::string& s) {
        CumulativeSumND<6>::Index p;
        for (int d = 0; d < 6; ++d) p[d] = s[d] - '0';
        return p;
    };
    CumulativeSumND<6> cs({10, 10, 10, 10, 10, 10});
    int n;
    std::cin >> n;
    while (n--) {
        std::string s;
        long v;
        std::cin >> s >> v;
        cs.set(digits(s), v);
    }
    cs.build();

    int q;
    std::cin >> q;
    while (q--) {
        std::string x, y;
        std::cin >> x >> y;
        auto lo = digits(x), hi = digits(y);
        // 閉区間を半開区間に直す。下端が上端を超える軸は空区間にする。
        for (int d = 0; d < 6; ++d) hi[d] = std::max(lo[d], hi[d] + 1);
        std::cout << cs.sum(lo, hi) << '\n';
    }
}
