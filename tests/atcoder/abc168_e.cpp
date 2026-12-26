#include "geometry/point_operations.hpp"
#include "math/modint.hpp"

#include <array>
#include <iostream>
#include <map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, zeros = 0;
    std::cin >> n;
    std::map<Point, std::array<int, 2>> groups;
    for (int i = 0; i < n; ++i) {
        Point p;
        std::cin >> p.x >> p.y;
        if (p == Point{}) {
            ++zeros;
            continue;
        }
        // 逆向きは同じ側。直交する 2 方向を、辞書順で小さい方をキーとする組にする。
        Point d = undirected_direction(p);
        Point e = undirected_direction(rotate90_ccw(d));
        if (d < e) ++groups[d][0];
        else ++groups[e][1];
    }
    mint1000000007 ways = 1;
    for (const auto& [key, counts] : groups) {
        auto [a, b] = counts;
        // どちらか片方から選ぶ。何も選ばない場合だけが二重に数えられる。
        ways *= mint1000000007(2).pow(a) + mint1000000007(2).pow(b) - 1;
    }
    // 全体の空集合を除く。零ベクトルは単独でしか選べない。
    std::cout << ways - 1 + zeros << '\n';
}
