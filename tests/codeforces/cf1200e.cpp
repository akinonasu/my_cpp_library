#include "string/kmp.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::string ans;
    while (n--) {
        std::string word;
        std::cin >> word;
        // 右の単語の長さを超える重なりはないので、ans 全体を調べる必要はない。
        ans += word.substr(suffix_prefix_overlap(ans, word));
    }
    std::cout << ans << '\n';
}
