#include "string/manacher.hpp"

#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    // longest() は最長の回文が占める半開区間 [l, r) を返す。
    auto [l, r] = Manacher(s).longest();
    std::cout << r - l << '\n';
}
