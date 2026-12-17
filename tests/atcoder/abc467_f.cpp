#include "algorithm/coordinate_compress.hpp"
#include "data_structure/add_clamp.hpp"
#include "data_structure/segtree/segtree.hpp"

#include <iostream>
#include <vector>

struct Query {
    int type, i;
    long x;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long> a(n), b(n);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;
    std::vector<Query> queries(q);
    for (auto& [type, i, x] : queries) {
        std::cin >> type >> i >> x;
        --i;
        if (type == 2) b.push_back(x);
    }

    // B が大きい順に送る。後ろから見て、残りの完了時間 x の手前に
    // 同じ B のメールをまとめて挿入すると max(x, B) + ΣA となる。
    using F = monoid::AddClamp;
    auto [rank, values] = coordinate_compress(b);
    int m = int(values.size());
    std::vector<long> sum(m);
    MonoidSegTree<F> seg(m);
    auto adjust = [&](int k, long delta) {
        sum[k] += delta;
        seg.set(k, sum[k] == 0 ? F::e() : F::chmax(values[k]).then(F::add(sum[k])));
    };
    for (int i = 0; i < n; ++i) adjust(rank[i], a[i]);

    int next = n;
    for (auto [type, i, x] : queries) {
        adjust(rank[i], -a[i]);
        if (type == 1)
            a[i] = x;
        else
            rank[i] = rank[next++];
        adjust(rank[i], a[i]);
        std::cout << seg.all_prod()(0) << '\n';
    }
}
