#include "grid_graph/prefix_sum_2d.hpp"

#include <iostream>
#include <vector>

int main() {
    long a, b, c, d;
    std::cin >> a >> b >> c >> d;

    // 単位正方形の「黒い面積の 2 倍」。行は y、列は x で、縦 2・横 4 マスの周期。
    PrefixSum2D<int> tile(std::vector<std::vector<int>>{{2, 1, 0, 1}, {1, 2, 1, 0}});
    std::cout << tile.periodic_sum(b, a, d, c) << '\n';
}
