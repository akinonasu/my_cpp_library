#include "algorithm/dp/dynamic_subset_sum.hpp"
#include "math/modular/modint.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q, k;
    std::cin >> q >> k;
    DynamicSubsetSum<mint> dp(k);
    while (q--) {
        char op;
        int x;
        std::cin >> op >> x;
        if (op == '+')
            dp.add(x);
        else
            dp.erase(x);
        std::cout << dp.count(k) << '\n';
    }
}
