#include "string/prefix_substring_lcs.hpp"

#include <array>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::string s, t;
    std::cin >> q >> s >> t;
    std::vector<std::array<int, 3>> queries(q);
    for (auto& [a, l, r] : queries) std::cin >> a >> l >> r;
    for (int x : prefix_substring_lcs(s, t, queries)) std::cout << x << '\n';
}
