#pragma once
#include <cstdint>
#include <vector>
#include "../geometry.hpp"

// 凸多角形で dir との内積が最大の頂点の最小添字。空なら -1、零方向なら空でない限り 0。
// convex_hull(points) のように辺の途中の点や重複を含めない。始点は任意、時計回りも可。
// 座標・方向は long 全域。頂点数 n は int に収まること。時間 O(log(n+2))、追加空間 O(1)。
inline int convex_support(const std::vector<Point>& poly, Point dir) {
    int n = int(poly.size());
    if (n == 0) return -1;
    // 内積を直接足さず、差の各項を左右に分けて 128 bit のオーバーフローを避ける。
    auto less = [&](int i, int j) {
        return (__int128_t(poly[i].x) - poly[j].x) * dir.x < (__int128_t(poly[j].y) - poly[i].y) * dir.y;
    };
    if (n == 1 || (!less(0, 1) && !less(0, n - 1))) return 0;
    bool forward = less(0, 1);
    auto id = [&](int i) { return forward ? i : n - i; };

    // 頂点 0 から上る向きにたどる。最大点を過ぎて再び上り始めても内積は始点以下。
    int l = 1, r = n - 1;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (less(0, id(m)) && less(id(m), id(m + 1)))
            l = m + 1;
        else
            r = m;
    }
    int i = id(l);
    if (!forward && i > 0 && !less(i - 1, i)) return i - 1;
    return i;
}
