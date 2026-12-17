#include "data_structure/wavelet_matrix.hpp"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n), count(m + 1), order(m);
    for (int& v : a) {
        std::cin >> v;
        ++count[v];
    }
    std::iota(order.begin(), order.end(), 1);
    std::sort(order.begin(), order.end(), [&](int x, int y) { return count[x] < count[y]; });
    WaveletMatrix<int, void> wm(order);

    // start[i] は order[i] が最少組に加わる位置（0 始まり）。同数の値は同時に加わる。
    std::vector<long> start(m, n);
    for (int i = 1; i < m; ++i) {
        start[i] = start[i - 1] + long(i) * (count[order[i]] - count[order[i - 1]]);
    }

    int q;
    std::cin >> q;
    while (q--) {
        long x;
        std::cin >> x;
        --x;
        if (x < n) {
            std::cout << a[x] << '\n';
            continue;
        }
        // 次に参加者が増えるまで、先頭 k 個の値を小さい順に繰り返す。
        int k = int(std::upper_bound(start.begin(), start.end(), x) - start.begin());
        int rank = int((x - start[k - 1]) % k);
        std::cout << wm.kth_smallest(0, k, rank) << '\n';
    }
}
