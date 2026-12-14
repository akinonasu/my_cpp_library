#include "data_structure/li_chao_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    // 初期線分も追加操作として扱う。問い合わせのときは l に座標を入れる。
    struct Query {
        int type = 0;
        long l, r, a, b;
    };
    std::vector<Query> queries(n + q);
    std::vector<long> xs;
    xs.reserve(q);
    for (int i = 0; i < n + q; ++i) {
        auto& [type, l, r, a, b] = queries[i];
        if (i >= n) std::cin >> type;
        if (type == 0)
            std::cin >> l >> r >> a >> b;
        else {
            std::cin >> l;
            xs.push_back(l);
        }
    }

    LiChaoTree tree(xs);
    for (const auto& [type, l, r, a, b] : queries) {
        if (type == 0) {
            tree.add_segment(l, r, a, b);
        } else {
            auto [found, y] = tree.query(l);
            if (found)
                std::cout << y << '\n';
            else
                std::cout << "INFINITY\n";
        }
    }
}
