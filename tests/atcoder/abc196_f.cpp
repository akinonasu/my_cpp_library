#include "math/convolution/convolution.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s, t;
    std::cin >> s >> t;
    int n = int(s.size()), m = int(t.size());
    std::vector<int> a(n), b(m);
    for (int i = 0; i < n; ++i) a[i] = s[i] - '0';
    int ones = 0;
    for (int j = 0; j < m; ++j) {
        b[m - 1 - j] = t[j] - '0';
        ones += b[m - 1 - j] + a[j];
    }

    // T を反転して畳み込むと、係数 i+m-1 は両方が 1 の位置の個数。これは法より小さい。
    auto both = convolution(a, b);
    int ans = m;
    for (int i = 0; i + m <= n; ++i) {
        // 2 列の 1 の総数から、両方が 1 の分を 2 回引くと不一致数が残る。
        ans = std::min(ans, ones - 2 * both[i + m - 1]);
        if (i + m < n) ones += a[i + m] - a[i];
    }
    std::cout << ans << '\n';
}
