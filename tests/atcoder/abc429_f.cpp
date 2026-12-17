#include "data_structure/min_plus_matrix.hpp"
#include "data_structure/segtree/segtree.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::string grid[3];
    for (auto& row : grid) std::cin >> row;

    // 最短路が同じ列境界を往復するなら、最後にもう一度渡るので 3 行とも通れる。
    // すると往復部分を左の列内の上下移動で短縮できるため、左移動は不要。
    using M = monoid::MinPlusMatrix<3>;
    auto column = [&](int c) {
        M cost;
        for (int i = 0; i < 3; ++i) {
            for (int j = i; j < 3 && grid[j][c] == '.'; ++j) {
                cost[i][j] = cost[j][i] = j - i;
            }
        }
        return cost;
    };

    // 各列での上下移動だけを左から合成する。構築・空間 O(N)、反転ごとに O(log N)。
    std::vector<M> cols(n);
    for (int c = 0; c < n; ++c) cols[c] = column(c);
    MonoidSegTree<M> seg(cols);
    int q;
    std::cin >> q;
    while (q--) {
        int r, c;
        std::cin >> r >> c;
        --r;
        --c;
        grid[r][c] = grid[r][c] == '.' ? '#' : '.';
        seg.set(c, column(c));
        long vertical = seg.all_prod()[0][2];
        std::cout << (vertical == M::inf ? -1 : vertical + n - 1) << '\n';
    }
}
