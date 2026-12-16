#include "string/minimum_rotation.hpp"

#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    std::cout << minimum_rotation(s) << '\n';

    // a と z、b と y、…を入れ替えると、辞書順最大の回転が最小になる。
    std::string inverted = s;
    for (char& c : inverted) c = 'z' - (c - 'a');
    int i = minimum_rotation_index(inverted);
    std::cout << s.substr(i) << s.substr(0, i) << '\n';
}
