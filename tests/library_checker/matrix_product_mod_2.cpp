#include <algorithm>
#include <bitset>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<std::string> a(n);
    for (auto& row : a) std::cin >> row;

    // B の行を 8 本ずつ読み、各部分集合の XOR を表にする。
    using Row = std::bitset<4096>;
    std::vector<Row> c(n), table(256);
    std::string s;
    for (int j = 0; j < m; j += 8) {
        int len = std::min(8, m - j);
        for (int d = 0; d < len; ++d) {
            std::cin >> s;
            Row b;
            for (int t = 0; t < k; ++t) b[t] = s[t] == '1';
            for (int mask = 0; mask < (1 << d); ++mask) table[(1 << d) | mask] = table[mask] ^ b;
        }

        // A の各行の対応するビットが、足すべき行の集合を表す。
        for (int i = 0; i < n; ++i) {
            int mask = 0;
            for (int d = 0; d < len; ++d) mask |= (a[i][j + d] - '0') << d;
            c[i] ^= table[mask];
        }
    }
    for (const auto& row : c) {
        for (int j = 0; j < k; ++j) s[j] = char('0' + row[j]);
        std::cout << s << '\n';
    }
}
