#include "string/longest_common_substring_many.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<std::string> texts(2);
    std::cin >> texts[0] >> texts[1];
    // 出現位置も同時に求める。共通部分が空なら開始位置も両方 0 になる。
    auto [len, pos] = longest_common_substring_many(texts);
    std::cout << pos[0] << ' ' << pos[0] + len << ' ' << pos[1] << ' ' << pos[1] + len << '\n';
}
