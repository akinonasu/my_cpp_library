#include "geometry/arg_sort.hpp"
#include "geometry/geometry.hpp"
#include "string/kmp.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    auto read_shape = [&] {
        std::vector<Point> p(n);
        Point sum;
        for (auto& v : p) {
            std::cin >> v.x >> v.y;
            sum = sum + v;
        }

        // 重心を原点に移し、分数を避けるため座標を n 倍する。
        for (auto& v : p) v = v * n - sum;
        std::erase(p, Point{});
        p = arg_sort(p);

        // 回転しても変わらない長さの二乗・隣接方向の内積と外積で円環を表す。
        // 同じ向きの点は原点に近い順。外積の符号によって鏡映も区別できる。
        int m = int(p.size());
        std::vector<std::array<long, 3>> shape(m);
        for (int i = 0; i < m; ++i) {
            Point a = p[i], b = p[(i + 1) % m];
            shape[i] = {dot(a, a), dot(a, b), cross(a, b)};
        }
        return shape;
    };
    auto s = read_shape(), t = read_shape();

    // 同じ点数なら列の長さの差は重心にある点の有無の差。
    // 回転による偏角順のずれを巡回シフトの一致判定に帰着する。
    bool same = false;
    if (s.size() == t.size()) {
        auto text = s;
        text.insert(text.end(), s.begin(), s.end());
        same = !kmp_search(text, t).empty();
    }
    std::cout << (same ? "Yes" : "No") << '\n';
}
