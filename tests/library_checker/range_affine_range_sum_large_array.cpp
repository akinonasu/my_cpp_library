#include "data_structure/segtree/lazy_segtree.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    struct Query {
        int t, l, r;
        mint b, c;
    };
    std::vector<Query> queries(q);
    std::vector<int> xs{0, n};
    xs.reserve(2 * q + 2);
    for (auto& [t, l, r, b, c] : queries) {
        std::cin >> t >> l >> r;
        if (t == 0) std::cin >> b >> c;
        xs.push_back(l);
        xs.push_back(r);
    }
    std::sort(xs.begin(), xs.end());
    xs.erase(std::unique(xs.begin(), xs.end()), xs.end());

    // 端点を圧縮し、各葉には元の区間長を持たせて加算分を正しく数える。
    std::vector<SumNode<mint>> leaves;
    for (int i = 1; i < int(xs.size()); ++i) leaves.emplace_back(0, xs[i] - xs[i - 1]);
    RangeAffineSum<mint> seg(leaves);
    auto index = [&](int x) { return int(std::lower_bound(xs.begin(), xs.end(), x) - xs.begin()); };
    for (const auto& [t, l, r, b, c] : queries) {
        if (t == 0)
            seg.apply(index(l), index(r), {b, c});
        else
            std::cout << seg.prod(index(l), index(r)).sum << '\n';
    }
}
