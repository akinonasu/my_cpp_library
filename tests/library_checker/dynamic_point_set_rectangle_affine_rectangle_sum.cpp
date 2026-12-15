#include "data_structure/rectangle_affine_sum.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<std::pair<int, int>> points(n);
    std::vector<mint> weights(n);
    for (int i = 0; i < n; ++i) std::cin >> points[i].first >> points[i].second >> weights[i];
    struct Query {
        int t, l, d, r, u;
        mint a, b;
    };
    std::vector<Query> queries(q);
    // 点の座標だけを先に登録。追加は未使用の添字への代入に置き換える。
    for (auto& [t, l, d, r, u, a, b] : queries) {
        std::cin >> t;
        if (t == 0) {
            int x, y;
            std::cin >> x >> y >> a;
            l = int(points.size());
            points.emplace_back(x, y);
        } else if (t == 1) {
            std::cin >> l >> a;
        } else {
            std::cin >> l >> d >> r >> u;
            if (t == 3) std::cin >> a >> b;
        }
    }
    // 矩形の境界だけで平面を区切る。区切りのない範囲は同じ座標にしても、
    // どのクエリに含まれるかは変わらず、幅の広い矩形で余分な分割を避けられる。
    auto compress = [&](bool by_y) {
        std::vector<int> cuts;
        for (auto& e : queries) {
            if (e.t < 2) continue;
            cuts.push_back(by_y ? e.d : e.l);
            cuts.push_back(by_y ? e.u : e.r);
        }
        std::sort(cuts.begin(), cuts.end());
        cuts.erase(std::unique(cuts.begin(), cuts.end()), cuts.end());
        auto rank = [&](int x) { return int(std::upper_bound(cuts.begin(), cuts.end(), x) - cuts.begin()); };
        for (auto& [x, y] : points) {
            int& v = by_y ? y : x;
            v = rank(v);
        }
        for (auto& e : queries) {
            if (e.t < 2) continue;
            int& a = by_y ? e.d : e.l;
            int& b = by_y ? e.u : e.r;
            a = rank(a);
            b = rank(b);
        }
    };
    compress(false);
    compress(true);
    RectangleAffineSum<mint, int> tree(points, weights);
    for (auto [t, l, d, r, u, a, b] : queries) {
        if (t <= 1) tree.set(l, a);
        if (t == 2) std::cout << tree.sum(l, d, r, u) << '\n';
        if (t == 3) tree.apply(l, d, r, u, a, b);
    }
}
