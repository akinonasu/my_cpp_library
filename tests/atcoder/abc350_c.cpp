#include "algorithm/inverse_permutation.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) {
        std::cin >> x;
        --x;
    }
    auto pos = inverse_permutation(a);
    std::vector<std::pair<int, int>> ans;
    for (int i = 0; i < n; ++i) {
        int j = pos[i];
        if (i == j) continue;
        // 値 i を正しい位置へ。交換前の 2 つの値の位置も同時に更新する。
        std::swap(pos[a[i]], pos[a[j]]);
        std::swap(a[i], a[j]);
        ans.emplace_back(i + 1, j + 1);
    }
    std::cout << ans.size() << '\n';
    for (auto [i, j] : ans) std::cout << i << ' ' << j << '\n';
}
