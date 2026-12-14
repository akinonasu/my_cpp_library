#include "math/summatory_totient.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    long n;
    std::cin >> n;
    // 総和は long に収まらないので、剰余を取ってから変換する。
    std::cout << static_cast<long>(summatory_totient(n) % 998244353) << '\n';
}
