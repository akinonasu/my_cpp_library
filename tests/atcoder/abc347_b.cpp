#include "string/suffix_automaton.hpp"

#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    // 同じ文字列が何度現れても 1 種類。空文字列は含まない。
    std::cout << SuffixAutomaton<>(s).distinct_count() << '\n';
}
