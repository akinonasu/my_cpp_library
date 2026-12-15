#include "math/count_perfect_powers.hpp"

#include <iostream>

int main() {
    long n;
    std::cin >> n;

    // 64 = 2^6 = 4^3 = 8^2 のような重複は除かれる。底が 1 の場合だけ別に足す。
    std::cout << count_perfect_powers(n) + 1 << '\n';
}
