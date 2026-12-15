#include "string/manacher.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    Manacher pal(s);
    // 末尾の回文をなるべく長く残し、その手前の部分だけを逆順で付け足す。
    int n = int(s.size()), l = 0;
    while (!pal.is_palindrome(l, n)) ++l;
    for (int i = l - 1; i >= 0; --i) s += s[i];
    std::cout << s << '\n';
}
