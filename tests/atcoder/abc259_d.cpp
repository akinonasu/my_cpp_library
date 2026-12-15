#include "data_structure/unionfind/unionfind.hpp"
#include "geometry/circle_intersections.hpp"
#include "geometry/geometry.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    Point s, t;
    std::cin >> n >> s.x >> s.y >> t.x >> t.y;
    std::vector<Point> center(n);
    std::vector<long> radius(n);
    // 始点・終点も頂点にし、それぞれを通るすべての円周と結ぶ。
    UnionFind uf(n + 2);
    for (int i = 0; i < n; ++i) {
        std::cin >> center[i].x >> center[i].y >> radius[i];
        if (squared_distance(s, center[i]) == radius[i] * radius[i]) uf.merge(n, i);
        if (squared_distance(t, center[i]) == radius[i] * radius[i]) uf.merge(n + 1, i);
        for (int j = 0; j < i; ++j) {
            // 接する場合（1 点）も円周が一致する場合（-1）も乗り移れる。
            if (circle_intersections(center[i], radius[i], center[j], radius[j]).count != 0) uf.merge(i, j);
        }
    }
    std::cout << (uf.same(n, n + 1) ? "Yes" : "No") << '\n';
}
