#include "grid_graph/grid_tiling.hpp"

#include <iostream>

int main() {
    int n;
    std::cin >> n;
    // 外側の余白を取り除くと、平行移動の分を無視して図形を比較できる。
    auto s = StringGrid::read(n, n).trim();
    auto t = StringGrid::read(n, n).trim();
    for (int i = 0; i < 4; ++i) {
        if (s == t) {
            std::cout << "Yes\n";
            return 0;
        }
        s = s.rotate90();
    }
    std::cout << "No\n";
}
