#include "graph/ordered_label_cut.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    OrderedLabelCut cut(n * n, 2);
    const std::vector<std::vector<long>> mismatch{{0, 1}, {1, 0}};
    for (int r = 0; r < n; ++r) {
        std::string row;
        std::cin >> row;
        for (int c = 0; c < n; ++c) {
            int v = r * n + c;
            // 市松模様の片側だけ反転すると、元の「異色」が新しい「同色」に変わる。
            if (row[c] != '?') cut.fix(v, (row[c] == 'B') ^ ((r + c) & 1));
            if (r > 0) cut.add_pair(v - n, v, mismatch);
            if (c > 0) cut.add_pair(v - 1, v, mismatch);
        }
    }

    // 全ての隣接辺から、どうしてもラベルが異なる辺の最小本数を引く。
    std::cout << 2L * n * (n - 1) - long(cut.solve().first) << '\n';
}
