#include "math/modint.hpp"

#include <iostream>
#include <string>

int main() {
    long n;
    std::cin >> n;

    // 1 個分の桁をずらす倍率を公比にして n 個の和を取る。桁数と n の積は作らない。
    mint ratio = mint(10).pow(std::to_string(n).size());
    mint sum = ratio == 1 ? mint(n) : (ratio.pow(n) - 1) / (ratio - 1);
    std::cout << n * sum << '\n';
}
