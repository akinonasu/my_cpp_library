#include "string/kmp.hpp"

#include <iostream>
#include <string>

int main() {
    int n;
    std::string s;
    std::cin >> n >> s;

    // kmp_search が返す一致開始位置の個数が答え。
    std::cout << kmp_search(s, "ABC").size() << '\n';
}
