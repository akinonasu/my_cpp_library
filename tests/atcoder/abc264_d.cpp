#include "algorithm/inversion_num.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string s;
    std::cin >> s;

    // 各文字を目標の位置に置き換えると、最小の隣接交換回数はその列の転倒数。
    const std::string target = "atcoder";
    std::vector<int> positions;
    for (char c : s) positions.push_back(int(target.find(c)));
    std::cout << inversion_number(positions) << '\n';
}
