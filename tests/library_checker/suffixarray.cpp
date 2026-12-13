#include "string/suffix/suffix_array.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    auto sa = suffix_array(s);
    for (int i = 0; i < int(sa.size()); ++i) {
        if (i) std::cout << ' ';
        std::cout << sa[i];
    }
    std::cout << '\n';
}
