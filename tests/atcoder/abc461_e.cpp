#include "data_structure/fenwick_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;

    // 行の最終更新時刻が列より新しいマスだけが黒。同時刻は未更新同士なので白。
    // 各時刻に最後に塗った行数・列数を持ち、色が変わるマスだけを数える。
    std::vector<int> row(n), col(n);
    FenwickTree<int> rows(q + 1), cols(q + 1);
    rows.add(0, n);
    cols.add(0, n);
    long black = 0;
    for (int t = 1; t <= q; ++t) {
        int type, x;
        std::cin >> type >> x;
        --x;
        if (type == 1) {
            black += cols.sum(row[x], t);
            rows.add(row[x], -1);
            rows.add(t, 1);
            row[x] = t;
        } else {
            black -= rows.sum(col[x] + 1, t);
            cols.add(col[x], -1);
            cols.add(t, 1);
            col[x] = t;
        }
        std::cout << black << '\n';
    }
}
