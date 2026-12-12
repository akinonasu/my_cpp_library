#pragma once
#include <string_view>
#include <vector>

// pi[i] は s[0, i+1) の接頭辞かつ接尾辞で、全体より短いものの最大長。
// 空なら空配列。時間 O(n)、結果を除く追加空間 O(1)。
inline std::vector<int> prefix_function(std::string_view s) {
    int n = int(s.size());
    std::vector<int> pi(n);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

// 長さ n の text で長さ m の pattern が始まる位置を重なりも含めて昇順に返す。
// 空パターンは 0 から n までの全位置に一致。時間 O(n+m)、結果を除く追加空間 O(m)。
inline std::vector<int> kmp_search(std::string_view text, std::string_view pattern) {
    int n = int(text.size()), m = int(pattern.size());
    std::vector<int> ans;
    if (m == 0) {
        ans.push_back(0);
        for (int i = 0; i < n; ++i) ans.push_back(i + 1);
        return ans;
    }
    auto pi = prefix_function(pattern);
    int j = 0;
    for (int i = 0; i < n; ++i) {
        while (j > 0 && text[i] != pattern[j]) j = pi[j - 1];
        if (text[i] == pattern[j]) ++j;
        if (j == m) {
            ans.push_back(i + 1 - m);
            j = pi[j - 1];
        }
    }
    return ans;
}

// s[i] == s[i+p] が範囲内で常に成り立つ最小の正の周期 p。末尾の繰り返しは途中でもよい。
// 空なら 0。時間・追加空間 O(n)。
inline int minimum_period(std::string_view s) {
    return s.empty() ? 0 : int(s.size()) - prefix_function(s).back();
}
