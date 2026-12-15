#include "string/suffix_array.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::string s, t;
    std::cin >> n >> s >> t;

    // 2 周分並べた文字列の先頭 n 箇所から始まる接尾辞で各回転を表す。
    // 回転が等しいと番兵まで同じ周期が続く。'#' < 'a'、'z' < '{' なので必ず s 側が先。
    std::string text = s + s + '#' + t + t + '{';
    int offset = 2 * n + 1;
    int seen = 0;
    long ans = 0;
    for (int i : suffix_array(text)) {
        if (i < n) ++seen;
        if (offset <= i && i < offset + n) ans += seen;
    }
    std::cout << ans << '\n';
}
