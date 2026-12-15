#include "math/two_square_sum.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    while (q--) {
        long n;
        std::cin >> n;
        auto ans = two_square_sum(n);
        std::cout << ans.size() << '\n';
        for (auto [x, y] : ans) std::cout << x << ' ' << y << '\n';
    }
}
