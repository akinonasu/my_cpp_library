#include "data_structure/segtree/lazy_segtree.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

struct Bar {
    int row, col, length, id;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w, n;
    std::cin >> h >> w >> n;
    std::vector<Bar> bars(n);
    for (int i = 0; i < n; ++i) {
        auto& b = bars[i];
        std::cin >> b.row >> b.col >> b.length;
        --b.col;
        b.id = i;
    }

    // 列が重なるバーは追い越せないので、下にあるものから着地させる。
    std::sort(bars.begin(), bars.end(), [](const Bar& a, const Bar& b) { return a.row > b.row; });
    RangeUpdateMin<int> top(std::vector<int>(w, h + 1));
    std::vector<int> answer(n);
    for (auto b : bars) {
        int l = b.col, r = l + b.length;
        // 各列の最上段の行番号を持つ。最も高い障害物の 1 行上にバー全体を置く。
        int row = top.prod(l, r) - 1;
        answer[b.id] = row;
        top.apply(l, r, row);
    }
    for (int row : answer) std::cout << row << '\n';
}
