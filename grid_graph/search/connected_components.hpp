#pragma once
#include <vector>
#include "../core/grid_base.hpp"

// 連結成分の番号とマス数。盤内の座標を渡す。壁の番号は -1、サイズは 0、same は常に偽。
// 構築・groups は時間・空間 O(HW)、count, size, same は O(1)。各成分内の座標は行優先。
struct GridComponents {
    Grid<int> id;
    std::vector<int> sizes;

    int count() const { return int(sizes.size()); }
    int size(GridPos p) const { return id[p] == -1 ? 0 : sizes[id[p]]; }
    bool same(GridPos p, GridPos q) const { return id[p] != -1 && id[p] == id[q]; }

    std::vector<std::vector<GridPos>> groups() const {
        std::vector<std::vector<GridPos>> res(count());
        for (int i = 0; i < count(); ++i) res[i].reserve(sizes[i]);
        for (int i = 0; i < id.size(); ++i) {
            auto p = id.pos(i);
            if (id[p] != -1) res[id[p]].push_back(p);
        }
        return res;
    }

    void dump() const {
#ifdef LOCAL
        id.dump();
#endif
    }
};

// passable(r, c) が真のマスを 4 近傍（<8> で 8 近傍）で連結成分に分ける。
// 各成分を行優先で初めて現れる順に 0 から付番する。判定 O(1) なら時間・空間 O(HW)。
template <int D = 4, class T, class F>
GridComponents grid_components(const Grid<T>& g, F passable) {
    GridComponents res{Grid<int>(g.h(), g.w(), -1), {}};
    std::vector<GridPos> stack;
    for (int i = 0; i < g.size(); ++i) {
        auto start = g.pos(i);
        if (res.id[start] != -1 || !passable(start.first, start.second)) continue;
        int k = res.count();
        res.sizes.push_back(0);
        res.id[start] = k;
        stack.push_back(start);
        while (!stack.empty()) {
            auto p = stack.back();
            stack.pop_back();
            ++res.sizes[k];
            for (auto to : g.template adj<D>(p)) {
                if (res.id[to] != -1 || !passable(to.first, to.second)) continue;
                res.id[to] = k;
                stack.push_back(to);
            }
        }
    }
    return res;
}

template <int D = 4>
GridComponents grid_components(const Grid<char>& g, char wall = '#') {
    return grid_components<D>(g, [&](int r, int c) { return g(r, c) != wall; });
}
