// ABC491向け独自練習問題（公式問題の解答ではありません）。
// Source: https://github.com/akinonasu/my_cpp_library/blob/main/math/predictions/abc491/circular_lights/solution.cpp
#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, k;
    std::string t;
    std::cin >> n >> k >> t;
    std::vector<long> c(n);
    for (auto& v : c) std::cin >> v;

    constexpr long inf = 1L << 60;
    std::vector<char> seen(n, false);
    std::array<long, 2> dp{0, inf};
    for (int s = 0; s < n; ++s) {
        if (seen[s]) continue;
        std::array<long, 2> cost{0, 0};
        std::array<int, 2> parity{0, 0};
        int i = s, x = 0;
        do {
            seen[i] = true;
            // 照明 0 を覆う開始位置は 0, n-k+1, ..., n-1。
            bool covers = (i == 0 || i > n - k);
            // 始点で 0 にする候補 x と、その全反転を比較。
            for (int b = 0; b < 2; ++b) {
                if (x ^ b) {
                    cost[b] += c[i];
                    if (covers) parity[b] ^= 1;
                }
            }
            i = (i + k) % n;
            x ^= (t[i] != t[(i + n - 1) % n]);
        } while (i != s);
        if (x != 0) {
            std::cout << -1 << '\n';
            return 0;
        }
        std::array<long, 2> ndp{inf, inf};
        for (int p = 0; p < 2; ++p) {
            if (dp[p] == inf) continue;
            for (int b = 0; b < 2; ++b) {
                int q = p ^ parity[b];
                ndp[q] = std::min(ndp[q], dp[p] + cost[b]);
            }
        }
        dp = ndp;
    }
    long ans = dp[t[0] - '0'];
    std::cout << (ans == inf ? -1 : ans) << '\n';
}
