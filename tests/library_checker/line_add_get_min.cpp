#include "data_structure/li_chao_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    // 初期直線も追加操作とみなし、問い合わせの座標だけを先に集める。
    struct Query {
        int type = 0;
        long a, b;
    };
    std::vector<Query> queries(n + q);
    std::vector<long> xs;
    xs.reserve(q);
    for (int i = 0; i < n + q; ++i) {
        auto& [type, a, b] = queries[i];
        if (i >= n) std::cin >> type;
        if (type == 0)
            std::cin >> a >> b;
        else {
            std::cin >> a;
            xs.push_back(a);
        }
    }

    LiChaoTree tree(xs);
    for (const auto& [type, a, b] : queries) {
        if (type == 0)
            tree.add_line(a, b);
        else
            std::cout << tree.query(a).second << '\n';
    }
}
