#include "string/lyndon_factorization.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    // 分割位置は先頭の 0 と各因子 [l, r) の右端。
    std::cout << 0;
    for (auto [l, r] : lyndon_factorization(s)) std::cout << ' ' << r;
    std::cout << '\n';
}
