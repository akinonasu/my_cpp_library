#include "algorithm/doubling.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    // S_t を添字 t + 1 に格納。各版は末尾から逆順に並ぶ size 個の要素で表す。
    std::vector<int> tail(q + 1), size(q + 1), value(q + 1);
    Doubling<> prev(q + 1, q);
    std::vector<std::pair<int, int>> queries;
    for (int i = 1; i <= q; ++i) {
        int type, t;
        std::cin >> type >> t;
        ++t;
        if (type == 0) {
            std::cin >> value[i];
            prev.set_next(i, tail[t]);
            tail[i] = i;
            size[i] = size[t] + 1;
        } else {
            // 先頭の削除では末尾を変えない。削除した要素は末尾から削除後の長さだけ戻った位置。
            tail[i] = tail[t];
            size[i] = size[t] - 1;
            queries.emplace_back(tail[i], size[i]);
        }
    }
    prev.build();
    for (auto [v, k] : queries) std::cout << value[prev.jump(v, k)] << '\n';
}
