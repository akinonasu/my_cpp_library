#include "data_structure/segtree/compressed_segtree_2d.hpp"

#include <algorithm>
#include <iostream>
#include <tuple>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::tuple<long, long, long, long>> events;
    std::vector<std::pair<long, long>> points;
    for (int i = 0; i < n; ++i) {
        long t, x, y, a;
        std::cin >> t >> x >> y >> a;
        if (t < x + y) continue;
        long u = t - y - x, v = t - y + x;
        events.emplace_back(y, u, v, a);
        points.emplace_back(u, v);
    }

    // 移動できるのは y, u, v がすべて非減少のとき。y が等しい場合も u, v 順に処理する。
    std::sort(events.begin(), events.end());
    CompressedSegTree2D<long, [](long a, long b) { return std::max(a, b); }, [] { return 0L; }> best(points);
    for (auto [y, u, v, a] : events) {
        // 既存の (u, v) も矩形に含み、a は正なのでそのまま代入できる。
        best.set(u, v, best.prod(0, 0, u + 1, v + 1) + a);
    }
    std::cout << best.all_prod() << '\n';
}
