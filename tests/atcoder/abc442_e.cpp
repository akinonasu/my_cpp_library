#include "geometry/arg_sort.hpp"
#include "geometry/geometry.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y;

    // 同じ向きの点は偏角順で連続する。外積が 0 でも内積が負なら逆向き。
    auto order = arg_sort_indices(points);
    std::vector<int> left(n), right(n);
    for (int l = 0, r; l < n; l = r) {
        Point p = points[order[l]];
        r = l + 1;
        while (r < n && cross_wide(p, points[order[r]]) == 0 && dot_wide(p, points[order[r]]) > 0) ++r;
        for (int i = l; i < r; ++i) {
            left[order[i]] = l;
            right[order[i]] = r;
        }
    }

    while (q--) {
        int a, b;
        std::cin >> a >> b;
        --a;
        --b;
        // 時計回りの a → b は反時計回りの b → a。両端の向きの点も全て含める。
        int count = right[a] - left[b];
        if (count <= 0) count += n;
        std::cout << count << '\n';
    }
}
