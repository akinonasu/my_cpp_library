#include "string/manacher.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    // 文字と文字間を交互に中心とした最長回文の長さをそのまま出力する。
    auto len = manacher(s);
    for (int i = 0; i < int(len.size()); ++i) {
        if (i) std::cout << ' ';
        std::cout << len[i];
    }
    std::cout << '\n';
}
