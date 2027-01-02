#include "algorithm/inversion_num.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n);
    std::vector<long> delta(m);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
        // 最大値から 0 に戻る位置 i は、左の i 個がプラス、右の n-1-i 個がマイナス。
        // 同時に戻る同値のペアは、両端での寄与が相殺される。
        delta[a[i]] += 2L * i - (n - 1);
    }
    long inv = inversion_number(a);
    for (int k = 0; k < m; ++k) {
        std::cout << inv << '\n';
        inv += delta[m - 1 - k];
    }
}
