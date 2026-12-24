#include "string/kmp.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        std::string a, b;
        std::cin >> a >> b;
        // 左に k 回シフトした文字列は周期列 a の位置 k から始まる。最初の一致が最小回数。
        auto positions = cyclic_match_positions(a, b);
        std::cout << (positions.empty() ? -1 : positions.front()) << '\n';
    }
}
