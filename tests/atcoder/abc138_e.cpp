#include "string/subsequence.hpp"

#include <iostream>
#include <string>

int main() {
    std::string s, t;
    std::cin >> s >> t;
    SubsequenceIndex index(s);

    // 各文字を最も早い位置で拾う。今の周期の残りになければ次の周期の先頭に戻る。
    long offset = 0;
    int pos = 0;
    for (char c : t) {
        int j = index.next(pos, c);
        if (j == -1) {
            offset += int(s.size());
            j = index.next(0, c);
            if (j == -1) {
                std::cout << -1 << '\n';
                return 0;
            }
        }
        pos = j + 1;
    }
    std::cout << offset + pos << '\n';
}
