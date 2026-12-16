#include "graph/general_weighted_matching.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<std::pair<int, long>>> g(n);
    // 無向辺は片方向だけの登録でもよいので、入力の上三角部分をそのまま渡す。
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            long w;
            std::cin >> w;
            g[i].emplace_back(j, w);
        }
    }

    // 選べるのは高々 8 辺で、総和は long に収まる。
    std::cout << long(general_weighted_matching(g).first) << '\n';
}
