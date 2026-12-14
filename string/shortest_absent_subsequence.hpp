#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <limits>
#include <string>
#include <string_view>
#include <vector>

// text の部分列でない最短の文字列のうち、alphabet の順で辞書順最小のものを返す。
// alphabet は空でなく重複のないバイト列。text 中の alphabet 外の文字は無視する。
// n = text.size() は int に収まること。文字種数 σ に対し時間 O(n+256)、空間 O(n/σ+256)。
inline std::string shortest_absent_subsequence(
    std::string_view text, std::string_view alphabet = "abcdefghijklmnopqrstuvwxyz") {
    assert(!alphabet.empty() && alphabet.size() <= 256 && text.size() <= std::numeric_limits<int>::max());
    int n = int(text.size()), sigma = int(alphabet.size());
    std::array<int, 256> rank;
    rank.fill(-1);
    for (int i = 0; i < sigma; ++i) {
        auto c = static_cast<unsigned char>(alphabet[i]);
        assert(rank[c] == -1);
        rank[c] = i;
    }

    // 右から全種類を含む最短の区間を切り出す。区間数 k なら長さ k の全ての語が部分列。
    std::vector<int> left{n};
    std::vector<char> seen(sigma);
    int kinds = 0;
    for (int i = n - 1; i >= 0; --i) {
        int c = rank[static_cast<unsigned char>(text[i])];
        if (c < 0 || seen[c]) continue;
        seen[c] = 1;
        if (++kinds == sigma) {
            left.push_back(i);
            std::fill(seen.begin(), seen.end(), 0);
            kinds = 0;
        }
    }

    // 次の区間より手前で読める文字では、残りの区間で続きが全て読める。
    // 読めない最小の文字で 1 区間を消費する。最後は末尾まで読めない文字を選ぶ。
    std::string ans;
    int pos = 0;
    for (auto it = left.rbegin(); it != left.rend(); ++it) {
        std::fill(seen.begin(), seen.end(), 0);
        while (pos < *it) {
            int c = rank[static_cast<unsigned char>(text[pos++])];
            if (c != -1) seen[c] = 1;
        }
        int c = 0;
        while (seen[c]) ++c;
        ans.push_back(alphabet[c]);
        while (pos < n && text[pos] != alphabet[c]) ++pos;
        if (pos < n) ++pos;
    }
    return ans;
}
