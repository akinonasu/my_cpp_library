#pragma once
#include <algorithm>
#include <array>
#include <string>
#include <string_view>
#include <vector>
#include "../suffix/suffix_array_index.hpp"

// 最小周期 p で長さが 2p 以上あり、周期 p のまま左右に延ばせない区間 [l, r) を列挙する。
// {p, l, r} の辞書順で重複なし。該当区間がなければ空配列。
// 任意のバイト列。n+1 は int に収まること。時間・追加空間 O((n+1) log(n+2))。
inline std::vector<std::array<int, 3>> enumerate_runs(std::string_view s) {
    int n = int(s.size());
    if (n < 2) return {};
    SuffixArrayIndex forward(s), backward(std::string(s.rbegin(), s.rend()));
    std::vector<std::array<int, 3>> runs;
    std::vector<int> stack;
    // 各 run は通常順・逆順の少なくとも一方で、最小周期長の Lyndon 語を根に持つ。
    for (int order = 0; order < 2; ++order) {
        stack.clear();
        for (int i = n - 1; i >= 0; --i) {
            // i より小さい接尾辞のうち最も近い j を探す。[i, j) が最長の Lyndon 語。
            while (!stack.empty()) {
                int j = stack.back(), h = forward.lcp(i, j);
                if (j + h < n) {
                    unsigned char a = s[i + h], b = s[j + h];
                    if (order == 0 ? a < b : a > b) {
                        stack.pop_back();
                        continue;
                    }
                }
                int p = j - i, left = backward.lcp(n - i, n - j);
                // 周期 p を左右に伸ばす。同じ根のうち最初の出現だけを使う。
                if (left < p && left + h >= p) runs.push_back({p, i - left, j + h});
                break;
            }
            stack.push_back(i);
        }
    }
    std::sort(runs.begin(), runs.end());
    runs.erase(std::unique(runs.begin(), runs.end()), runs.end());
    return runs;
}
