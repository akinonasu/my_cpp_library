#include "math/enumerate_sequence.hpp"

#include <iostream>

int main() {
    long a, b, d;
    std::cin >> a >> b >> d;

    // 初項 a、公差 d の等差数列を、両端を含む [a, b] の範囲で列挙する。
    for (long x : seq::ap_range(a, d, a, b)) std::cout << x << (x == b ? '\n' : ' ');
}
