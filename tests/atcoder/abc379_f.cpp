#include "algorithm/previous_greater_indices.hpp"
#include "data_structure/wavelet_matrix.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> h(n);
    for (int& x : h) std::cin >> x;

    // prev[j] は j より高い直前のビル。l 自身は遮らないので、l から見える条件は prev[j] <= l。
    WaveletMatrix<int, void> blockers(previous_greater_indices(h));
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        --l;
        --r;
        // j > r が l から見えれば、間の区間が短い r からも見える。
        std::cout << blockers.count_less_eq(r + 1, n, l) << '\n';
    }
}
