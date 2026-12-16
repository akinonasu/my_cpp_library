#include "math/quotient_ranges.hpp"

#include <iostream>

int main() {
    long n;
    std::cin >> n;

    // [l, r) では n / i が全て q なので、区間の長さを掛けてまとめて足す。
    long answer = 0;
    for_each_quotient(n, [&](long l, long r, long q) { answer += (r - l) * q; });
    std::cout << answer << '\n';
}
