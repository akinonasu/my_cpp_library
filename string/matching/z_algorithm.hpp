#pragma once
#include <algorithm>
#include <string_view>
#include <vector>

// z[i] に列 s と位置 i から始まる接尾辞の最長共通接頭辞長を返す。
// 空列なら空配列、それ以外では z[0] = n。n = s.size() は int に収まること。
// 添字アクセスと要素の等値比較が O(1) のとき時間 O(n)、結果を除く追加空間 O(1)。
template <class T>
std::vector<int> z_algorithm(const T& s) {
    int n = int(s.size());
    if (n == 0) return {};
    std::vector<int> z(n);
    z[0] = n;
    // [l, r) は、これまでに先頭と一致した区間のうち右端が最大のもの。
    int l = 0, r = 0;
    for (int i = 1; i < n; ++i) {
        if (i < r) z[i] = std::min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}

// 文字列リテラルでは終端のヌル文字を含めない。
inline std::vector<int> z_algorithm(const char* s) {
    return z_algorithm(std::string_view(s));
}
