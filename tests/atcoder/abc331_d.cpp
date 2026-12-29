#include "grid_graph/prefix_sum_2d.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<std::string> rows(n);
    for (auto& row : rows) std::cin >> row;
    PrefixSum2D<long> black(rows, 'B');

    while (q--) {
        int a, b, c, d;
        std::cin >> a >> b >> c >> d;
        // 入力は 0 始まりの閉区間なので、右下だけ 1 増やす。
        std::cout << black.periodic_sum(a, b, c + 1, d + 1) << '\n';
    }
}
