#include "data_structure/compressed_fenwick_tree_2d.hpp"

#include <iostream>
#include <utility>
#include <vector>

struct Sweets {
    long sum;
    int count;

    Sweets& operator+=(Sweets b) {
        sum += b.sum;
        count += b.count;
        return *this;
    }
    Sweets operator-(Sweets b) const { return {sum - b.sum, count - b.count}; }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    std::vector<std::pair<long, long>> points;
    // (-美味しさ, 添字) の辞書順なら、大きい順に同じ値も 1 個ずつ取れる。
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
        points.emplace_back(-a[i], i);
    }
    struct Query {
        int c, x, l, r;
        long k;
    };
    std::vector<Query> queries(q);
    for (auto& [c, x, l, r, k] : queries) {
        std::cin >> c >> x >> l >> r >> k;
        --c;
        --l;
        points.emplace_back(-x, c);
    }

    CompressedFenwickTree2D<Sweets> tree(points);
    for (int i = 0; i < n; ++i) tree.add(-a[i], i, {a[i], 1});
    for (auto [c, x, l, r, k] : queries) {
        tree.add(-a[c], c, {-a[c], -1});
        a[c] = x;
        tree.add(-x, c, {x, 1});
        // [l, r) 内で和が k に達する直前の個数に、境界の 1 個を足す。
        auto b = tree.prefix_search(l, r, [k](Sweets s) { return s.sum < k; });
        std::cout << (b.found ? b.prefix.count + 1 : -1) << '\n';
    }
}
