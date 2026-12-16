#include "data_structure/sparse_table.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<int> pos(n);
    for (int i = 0; i < n; ++i) {
        int p;
        std::cin >> p;
        pos[p - 1] = i;
    }

    // 連続する K 個の値を選ぶと、最初と最後の位置は逆順列の区間最小値・最大値になる。
    SparseMin<int> first(pos);
    SparseMax<int> last(pos);
    int ans = n;
    for (int l = 0; l + k <= n; ++l) {
        ans = std::min(ans, last.prod(l, l + k) - first.prod(l, l + k));
    }
    std::cout << ans << '\n';
}
