#include "string/subsequence.hpp"

#include <iostream>
#include <string>

int main() {
    std::string s, t;
    std::cin >> s >> t;
    SubsequenceIndex index(s);

    long pos = 0;
    for (char c : t) {
        pos = index.advance_periodic(pos, c, 1);
        if (pos == -1) break;
    }
    std::cout << pos << '\n';
}
