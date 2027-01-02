#include "algorithm/adjacent_swap_distance.hpp"

#include <array>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    std::array<int, 26> count{}, seen{};
    for (char c : s) ++count[c - 'a'];
    char center = 0;
    for (int i = 0; i < 26; ++i) {
        if (count[i] % 2 == 0) continue;
        if (center != 0) {
            std::cout << -1 << '\n';
            return 0;
        }
        center = char('a' + i);
    }

    // 同じ文字は追い越さない。各文字の前半を元の順で拾い、目標回文の左半分にする。
    std::vector<char> left;
    for (char c : s) {
        int i = c - 'a';
        if (seen[i]++ < count[i] / 2) left.push_back(c);
    }
    std::vector<char> target = left;
    if (center != 0) target.push_back(center);
    target.insert(target.end(), left.rbegin(), left.rend());
    std::cout << adjacent_swap_distance(std::vector<char>(s.begin(), s.end()), target) << '\n';
}
