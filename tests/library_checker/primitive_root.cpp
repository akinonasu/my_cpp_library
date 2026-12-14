#include "math/prime.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    while (q--) {
        long p;
        std::cin >> p;
        // 任意の原始根でよいので、最小のものを返す。p = 2 のときは 1。
        std::cout << prime::primitive_root(p) << '\n';
    }
}
