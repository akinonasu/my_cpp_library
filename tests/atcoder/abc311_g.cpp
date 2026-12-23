#include "graph/cartesian_tree.hpp"
#include "grid_graph/grid_base.hpp"
#include "grid_graph/prefix_sum_2d.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w;
    std::cin >> h >> w;
    Grid<int> g(h, w);
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) std::cin >> g(i, j);
    if (h > w) g = g.transpose();
    h = g.h();
    w = g.w();

    PrefixSum2D<long> sum(g);
    long ans = 0;
    std::vector<int> left(w), right(w);
    for (int top = 0; top < h; ++top) {
        std::vector<int> col_min(w, std::numeric_limits<int>::max());
        for (int bottom = top; bottom < h; ++bottom) {
            for (int j = 0; j < w; ++j) col_min[j] = std::min(col_min[j], g(bottom, j));
            auto tree = cartesian_tree(col_min);

            // 列区間の最左の最小値を j とすると、その区間は j の部分木に含まれる。
            // 部分木全体に広げても最小値は変わらず、全マスが正なので総和は減らない。
            for (int j = 0; j < w; ++j)
                left[j] = tree.left[j] == -1 ? j : left[tree.left[j]];
            for (int j = w - 1; j >= 0; --j) {
                right[j] = tree.right[j] == -1 ? j + 1 : right[tree.right[j]];
                ans = std::max(ans, col_min[j] * sum.sum(top, left[j], bottom + 1, right[j]));
            }
        }
    }
    std::cout << ans << '\n';
}
