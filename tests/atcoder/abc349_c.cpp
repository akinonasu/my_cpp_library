#include "string/subsequence.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s, t;
    std::cin >> s >> t;
    // 末尾の X は後から付けられるので、先頭 2 文字が部分列なら十分。
    if (t.back() == 'X') t.pop_back();
    for (char& c : t) c = char(c - 'A' + 'a');
    std::cout << (is_subsequence(t, s) ? "Yes" : "No") << '\n';
}
