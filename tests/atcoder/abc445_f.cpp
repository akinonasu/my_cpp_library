#include "data_structure/min_plus_matrix.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    using M = monoid::MinPlusMatrix<100>;
    // 使わない頂点への遷移は初期値の inf のままにする。
    M step;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) std::cin >> step[i][j];
    }

    // 0 歩の単位行列から始め、ちょうど K 歩の最小費用を求める。
    // D = 100 として時間 O(D^3 log(K+1))、空間 O(D^2)。
    M cost = M::e();
    while (k > 0) {
        if (k & 1) cost = M::op(cost, step);
        k >>= 1;
        if (k > 0) step = M::op(step, step);
    }
    for (int i = 0; i < n; ++i) std::cout << cost[i][i] << '\n';
}
