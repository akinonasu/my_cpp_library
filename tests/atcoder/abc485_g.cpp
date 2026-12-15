#include "string/suffix_array_index.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    // 座標圧縮で各要素を同じ幅（1〜3 バイト）にする。
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    auto values = a;
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    int width = values.size() <= 256 ? 1 : values.size() <= 65536 ? 2 : 3;
    std::string s;
    for (int x : a) {
        int rank = int(std::lower_bound(values.begin(), values.end(), x) - values.begin());
        for (int j = 0; j < width; ++j) s += char((rank >> (8 * j)) & 255);
    }
    SuffixArrayIndex forward(s), backward(std::string(s.rbegin(), s.rend()));
    std::vector<int> reversed(a.rbegin(), a.rend());

    // 最初の不一致を飛ばす前後で、一致する長さと不一致を 1 個まで許す長さを求める。
    auto extend = [&](const SuffixArrayIndex& index, const std::vector<int>& seq, int i, int j) {
        auto lcp = [&](int k) {
            if (j + k == n || seq[i + k] != seq[j + k]) return 0;
            // 途中のバイトまで一致した要素は含めない。
            return index.lcp(width * (i + k), width * (j + k)) / width;
        };
        int same = lcp(0), one = same;
        if (j + same < n) one += 1 + lcp(same + 1);
        return std::pair{same, one};
    };

    long answer = 0;
    for (int d = 1; 2 * d <= n; ++d) {
        // 長さ d の比較区間は p ≡ d-1 (mod d) をちょうど 1 つ含む。
        for (int p = d - 1; p + d < n; p += d) {
            auto [l0, l1] = extend(backward, reversed, n - p - d, n - p);
            auto [r0, r1] = extend(forward, a, p, p + d);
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
