#include "data_structure/wavelet_matrix.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <vector>

void check(const std::vector<int>& a) {
    int n = int(a.size());
    std::vector<long> w(n);
    std::iota(w.begin(), w.end(), 1L);
    WaveletMatrix<int, void> plain(a);
    WaveletMatrix<int, long> weighted(a, w);
    assert(plain.size() == n && weighted.size() == n);
    for (int i = 0; i < n; ++i) {
        assert(plain[i] == a[i] && weighted[i] == a[i]);
        assert(weighted.weight_at(i) == w[i]);
    }
    // 同値なら元の位置が先の要素から重みを加える。
    for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
            std::vector<int> order(r - l);
            std::iota(order.begin(), order.end(), l);
            std::stable_sort(order.begin(), order.end(), [&](int i, int j) { return a[i] < a[j]; });
            long sum = 0;
            assert(weighted.kth_smallest_sum(l, r, 0) == 0);
            for (int k = 0; k < r - l; ++k) {
                int i = order[k];
                assert(plain.kth_smallest(l, r, k) == a[i]);
                assert(weighted.kth_smallest(l, r, k) == a[i]);
                sum += w[i];
                assert(weighted.kth_smallest_sum(l, r, k + 1) == sum);
            }
        }
    }
}

int main() {
    check({});
    check({-1});
    check({3, 3, 3, 3});
    check({-1, -1, 0, 2, 2, 3});
    check({INT_MAX, -1, 0, INT_MIN, 0, -1, INT_MAX, 2});
    std::vector<int> a(65);
    for (int i = 0; i < 65; ++i) a[i] = i * 13 % 17 - 8;
    check(a);
    WaveletMatrix<int, void>({2, -1, 2}).dump();
}
