#include "grid_graph/prefix_sum_2d.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    PrefixSum2D<long> black(n, n);
    for (int r = 0; r < n; ++r) {
        std::string row;
        std::cin >> row;
        for (int c = 0; c < n; ++c) black.add(r, c, row[c] == 'B');
    }
    black.build();

    // [0, h) × [0, w) を、タイル全体・下端・右端・右下の端数に分ける。
    auto prefix = [&](int h, int w) {
        long count = black.sum(0, 0, n, n) * (h / n) * (w / n);
        count += black.sum(0, 0, h % n, n) * (w / n);
        count += black.sum(0, 0, n, w % n) * (h / n);
        return count + black.sum(0, 0, h % n, w % n);
    };
    while (q--) {
        int a, b, c, d;
        std::cin >> a >> b >> c >> d;
        // 入力は 0 始まりの閉区間なので、右下だけ 1 増やす。
        ++c;
        ++d;
        std::cout << prefix(c, d) - prefix(a, d) - prefix(c, b) + prefix(a, b) << '\n';
    }
}
