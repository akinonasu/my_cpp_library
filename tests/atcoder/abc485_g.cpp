#include "string/suffix_array_index.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    // 各整数を固定長の 4 バイトにし、LCP を 4 で割って完全に一致した要素だけを数える。
    std::string s;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        for (int j = 0; j < 4; ++j) s += char((x >> (8 * j)) & 255);
    }
    SuffixArrayIndex forward(s), backward(std::string(s.rbegin(), s.rend()));

    // 先頭の不一致を 1 個飛ばす前後で、不一致が 0 個以下・1 個以下の最長の長さを求める。
    auto extend = [&](const SuffixArrayIndex& index, int i, int j) {
        int same = index.lcp(4 * i, 4 * j) / 4;
        int one = same;
        if (j + same < n) {
            ++one;
            one += index.lcp(4 * (i + one), 4 * (j + one)) / 4;
        }
        return std::pair{same, one};
    };

    long answer = 0;
    for (int d = 1; 2 * d <= n; ++d) {
        // 長さ d の比較区間は p ≡ d-1 (mod d) をちょうど 1 つ含む。
        for (int p = d - 1; p + d < n; p += d) {
            auto [l0, l1] = extend(backward, n - p - d, n - p);
            auto [r0, r1] = extend(forward, p, p + d);
            // p より左に x 個、p から右に d-x 個取れる x ∈ [0, d) を数える。
            auto count = [&](int left, int right) {
                return std::max(0, std::min(left, d - 1) - std::max(0, d - right) + 1);
            };
            // 不一致が左右どちらかに 1 個ある場合。完全一致は両方から引く。
            answer += count(l1, r0) + count(l0, r1) - 2 * count(l0, r0);
        }
    }
    std::cout << answer << '\n';
}
