#include "math/combination.hpp"

#include <iostream>

int main() {
    int w, h;
    std::cin >> w >> h;
    Combination<mint1000000007> comb;
    std::cout << comb.C(long(h) + w - 2, h - 1) << '\n';
}
