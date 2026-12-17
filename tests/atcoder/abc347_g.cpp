#include "graph/ordered_label_cut.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    // 残った 0 を全て 1 にしても差は広がらない。1～5 をラベル 0～4 に対応させる。
    OrderedLabelCut cut(n * n, 5);
    std::vector<std::vector<long>> cost(5, std::vector<long>(5));
    for (int a = 0; a < 5; ++a) {
        for (int b = 0; b < 5; ++b) cost[a][b] = (a - b) * (a - b);
    }
    for (int v = 0; v < n * n; ++v) {
        int x;
        std::cin >> x;
        if (x != 0) cut.fix(v, x - 1);
        if (v >= n) cut.add_pair(v - n, v, cost);
        if (v % n != 0) cut.add_pair(v - 1, v, cost);
    }

    auto label = cut.solve().second;
    for (int v = 0; v < n * n; ++v) std::cout << label[v] + 1 << (v % n == n - 1 ? '\n' : ' ');
}
