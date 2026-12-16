#include "algorithm/previous_greater_indices.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> h(n);
    for (int& x : h) std::cin >> x;

    auto prev = previous_greater_indices(h);
    std::vector<long> volume(n + 1);
    for (int i = 0; i < n; ++i) {
        // 板 i を初めて越える直前、区画 k の水量は [k, i+1) の板の最大高さ。
        // 左の高い板 j までは以前の水量を使い、残り i-j 区画は高さ h[i] で満たす。
        int j = prev[i];
        volume[i + 1] = volume[j + 1] + long(i - j) * h[i];
        if (i > 0) std::cout << ' ';
        std::cout << volume[i + 1] + 1;
    }
    std::cout << '\n';
}
