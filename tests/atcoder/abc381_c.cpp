#include "utility/util.hpp"

#include <algorithm>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::string s;
    std::cin >> n >> s;
    auto runs = run_length_encoding(s);
    int ans = 1;  // 問題の保証より / 単独は選べる。
    for (int i = 1; i + 1 < int(runs.size()); ++i) {
        if (runs[i - 1].first != '1' || runs[i].first != '/' || runs[i].second != 1 || runs[i + 1].first != '2') continue;
        ans = std::max(ans, 1 + 2 * std::min(runs[i - 1].second, runs[i + 1].second));
    }
    std::cout << ans << '\n';
}
