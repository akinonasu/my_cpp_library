#include "string/edit_distance.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int k;
    std::string s, t;
    std::cin >> k >> s >> t;
    // 正確な距離は不要なので、k 回以内で到達できる範囲だけを調べる。
    std::cout << (edit_distance_at_most(s, t, k) ? "Yes" : "No") << '\n';
}
