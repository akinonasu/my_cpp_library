#include "data_structure/fast_unordered_map.hpp"
#include "utility/range_util.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    // 1 文字 5 bit、最大 6 文字なので int に収まる。
    std::vector<int> codes(n);
    for (int& code : codes) {
        std::string s;
        std::cin >> s;
        for (char c : s) code = (code << 5) | (c - 'a');
    }

    FastUnorderedMap<int, int> freq;
    freq.reserve(n);
    auto pairs = [&](int mask) {
        freq.clear();
        long count = 0;
        for (int code : codes) count += freq[code & ~mask]++;
        return count;
    };
    auto hide = [](int i) { return 31 << (5 * i); };

    // 1 文字を隠すと同じ組は m 回、距離 1 の組は 1 回一致する。
    long same = pairs(0);
    long one = -m * same;
    for (int i = 0; i < m; ++i) one += pairs(hide(i));

    // 2 文字を隠すと距離 0, 1, 2 の組はそれぞれ C(m,2), m-1, 1 回一致する。
    long two = -(m * (m - 1) / 2) * same - (m - 1) * one;
    for (auto [i, j] : combinations<2>(m)) two += pairs(hide(i) | hide(j));
    std::cout << same + one + two << '\n';
}
