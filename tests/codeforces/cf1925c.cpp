#include "string/shortest_absent_subsequence.hpp"

#include <iostream>
#include <string>
#include <string_view>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr std::string_view alphabet = "abcdefghijklmnopqrstuvwxyz";
    int t;
    std::cin >> t;
    while (t--) {
        int n, k, m;
        std::string s;
        std::cin >> n >> k >> m >> s;
        auto missing = shortest_absent_subsequence(s, alphabet.substr(0, k));
        if (int(missing.size()) > n) {
            std::cout << "YES\n";
        } else {
            // 部分列として現れない語は、後ろに文字を足しても部分列として現れない。
            missing.resize(n, 'a');
            std::cout << "NO\n" << missing << '\n';
        }
    }
}
