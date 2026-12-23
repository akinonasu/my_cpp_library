#include "string/suffix_array.hpp"
#include "utility/util.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // 値 x の連長 len が x 未満なら通れない。
    // len == x なら内部にも置ける。len > x なら部分列の端でのみ使えるので x#x とする。
    std::string s;
    for (auto [x, len] : run_length_encoding(a)) {
        char c = char('0' + x);
        if (len < x) {
            s += '#';
        } else if (len == x) {
            s += c;
        } else {
            s += c;
            s += '#';
            s += c;
        }
    }

    // 異なる 221 数列の個数は、'#' を含まない異なる空でない部分文字列の個数。
    // 各接尾辞で区切りの手前までを数え、直前の接尾辞との共通接頭辞を除く。
    int m = int(s.size());
    std::vector<int> len(m + 1);
    for (int i = m - 1; i >= 0; --i) {
        if (s[i] != '#') len[i] = len[i + 1] + 1;
    }
    auto sa = suffix_array(s);
    auto lcp = lcp_array(s, sa);
    long ans = 0;
    for (int i = 0; i < m; ++i) {
        ans += std::max(0, len[sa[i]] - (i == 0 ? 0 : lcp[i - 1]));
    }
    std::cout << ans << '\n';
}
