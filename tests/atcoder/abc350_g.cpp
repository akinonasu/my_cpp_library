#include "graph/link_cut_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    struct Path {
        int size;
        long sum;
    };
    auto op = [](Path a, Path b) { return Path{a.size + b.size, a.sum + b.sum}; };
    auto e = [] { return Path{0, 0}; };
    std::vector<Path> vertices(n);
    for (int i = 0; i < n; ++i) vertices[i] = {1, i};
    LinkCutTree<Path, op, e> forest(vertices);

    int last = 0;
    while (q--) {
        long a, b, c;
        std::cin >> a >> b >> c;
        auto decode = [&](long x) { return x * (1 + last) % 998244353; };
        int u = decode(b) % n, v = decode(c) % n;
        if (decode(a) % 2 == 0) {
            forest.link(u, v);
            continue;
        }

        // 森なので、共通の隣接点があるのはパスが両端を含めて 3 頂点のときだけ。
        // 番号の和から両端を引き、中央の頂点を 1 始まりに戻して次の復号にも使う。
        last = 0;
        if (forest.same(u, v)) {
            auto path = forest.prod(u, v);
            if (path.size == 3) last = int(path.sum - u - v) + 1;
        }
        std::cout << last << '\n';
    }
}
