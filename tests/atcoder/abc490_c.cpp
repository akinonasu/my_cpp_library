#include <algorithm>
#include <array>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int w;
    std::array<std::string, 2> s;
    std::cin >> w >> s[0] >> s[1];
    constexpr int neg = -1'000'000;
    // 直前の列で置かない・上に置く・下に置く、の3状態。
    std::array<int, 3> dp{0, neg, neg};
    for (int i = 0; i < w; ++i) {
        std::array<int, 3> next{std::max({dp[0], dp[1], dp[2]}), neg, neg};
        if (s[0][i] == '.') next[1] = 1 + std::max(dp[0], dp[2]);
        if (s[1][i] == '.') next[2] = 1 + std::max(dp[0], dp[1]);
        dp = next;
    }
    std::cout << std::max({dp[0], dp[1], dp[2]}) << '\n';
}
