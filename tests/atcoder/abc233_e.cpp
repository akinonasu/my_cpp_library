#include "math/big_integer.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    int digit_sum = 0;
    for (char c : s) digit_sum += c - '0';

    // 10^i の位の数字は 1 + 10 + ... + 10^i 倍されて和に現れる。
    const BigInt x(s);
    std::cout << (x * 10 - digit_sum) / 9 << '\n';
}
