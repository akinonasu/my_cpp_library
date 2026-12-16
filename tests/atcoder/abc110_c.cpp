#include "string/string_isomorphism.hpp"

#include <iostream>
#include <string>

int main() {
    std::string s, t;
    std::cin >> s >> t;

    // 文字の交換を繰り返す操作は、文字を一対一に置き換えることと同じ。
    std::cout << (is_string_isomorphic(s, t) ? "Yes" : "No") << '\n';
}
