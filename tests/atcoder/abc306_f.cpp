#include "algorithm/inversion_num.hpp"
#include "math/choose2.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n * m);
    for (int& x : a) std::cin >> x;
    for (int i = 0; i < n; ++i) {
        auto first = a.begin() + i * m;
        std::sort(first, first + m);
    }

    // 前の行の各要素は、後ろの行に自分より小さい値があるたびに順位が 1 増える。
    // 行内を昇順にすれば、各ペアの順位和 1 + ... + m からの増分を転倒数で一括して数えられる。
    long pairs = choose2(n);
    long base = long(m) * (m + 1) / 2;
    std::cout << pairs * base + inversion_number(a) << '\n';
}
