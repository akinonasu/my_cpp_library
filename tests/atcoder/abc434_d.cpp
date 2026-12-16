#include "grid_graph/prefix_sum_2d.hpp"

#include <iostream>
#include <vector>

struct Cloud {
    int u, d, l, r;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr int side = 2000;
    int n;
    std::cin >> n;
    std::vector<Cloud> clouds(n);
    PrefixSum2D<int> cover(side, side);
    for (auto& [u, d, l, r] : clouds) {
        std::cin >> u >> d >> l >> r;
        // 1 始まりの閉区間を 0 始まりの半開区間に直し、いもす法で雲を重ねる。
        --u;
        --l;
        cover.add_rect(u, l, d, r, 1);
    }
    cover.build();

    // 雲を 1 つ取り除いて新たに晴れるのは、その雲だけに覆われていたマス。
    int clear = 0;
    PrefixSum2D<int> single(side, side);
    for (int r = 0; r < side; ++r) {
        for (int c = 0; c < side; ++c) {
            int count = cover.get(r, c);
            if (count == 0) ++clear;
            if (count == 1) single.add(r, c, 1);
        }
    }
    single.build();
    for (auto [u, d, l, r] : clouds) {
        std::cout << clear + single.sum(u, l, d, r) << '\n';
    }
}
