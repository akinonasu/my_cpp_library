#include "string/shortest_unique_substring.hpp"
#include "string/suffix_array.hpp"

#include <algorithm>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s, t;
    std::cin >> s >> t;
    auto unique_s = shortest_unique_substring(s);
    auto unique_t = shortest_unique_substring(t);

    int split = int(s.size());
    std::string joined = s + '#' + t;
    auto sa = suffix_array(joined);
    auto lcp = lcp_array(joined, sa);
    int best = int(joined.size());
    // 両方で一意な語を先頭に持つ接尾辞は 2 本だけなので、接尾辞配列で隣り合う。
    for (int i = 0; i + 1 < int(sa.size()); ++i) {
        auto [p, q] = std::minmax(sa[i], sa[i + 1]);
        if (p >= split || q <= split) continue;
        int a = unique_s[p], b = unique_t[q - split - 1];
        if (a == -1 || b == -1) continue;
        // 両方で一意になる長さまで取り、共通接頭辞の範囲内に収まるかを見る。
        int len = std::max(a, b);
        if (len <= lcp[i]) best = std::min(best, len);
    }
    std::cout << (best == int(joined.size()) ? -1 : best) << '\n';
}
