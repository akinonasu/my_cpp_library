#include "math/large_factorial.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    // 初めて必要なときに作った階乗表は全ケースで共有される。
    while (t--) {
        int n;
        std::cin >> n;
        std::cout << large_factorial(n).val() << '\n';
    }
}
