#include "data_structure/monoid.hpp"
#include "data_structure/swag.hpp"
#include "grid_graph/grid_base.hpp"
#include "grid_graph/prefix_sum_2d.hpp"

#include <algorithm>
#include <iostream>

// 各行で幅 width の窓を滑らせ、左端ごとの最大値を返す。
Grid<long> row_maxima(const Grid<long>& a, int width) {
    Grid<long> best(a.h(), a.w() - width + 1);
    for (int r = 0; r < a.h(); ++r) {
        MonoidAggregateDeque<monoid::Max<long>> window;
        for (int c = 0; c < a.w(); ++c) {
            window.push_back(a(r, c));
            if (window.size() == width) {
                best(r, c + 1 - width) = window.prod();
                window.pop_front();
            }
        }
    }
    return best;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w, h1, w1, h2, w2;
    std::cin >> h >> w >> h1 >> w1 >> h2 >> w2;
    Grid<int> a(h, w);
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) std::cin >> a(r, c);
    PrefixSum2D<long> sum(a);

    // 全マスが正なので、白は各軸で黒と最大限重なるように置いてよい。
    h2 = std::min(h2, h1);
    w2 = std::min(w2, w1);
    Grid<long> white(h - h2 + 1, w - w2 + 1);
    for (int r = 0; r < white.h(); ++r)
        for (int c = 0; c < white.w(); ++c)
            white(r, c) = sum.sum(r, c, r + h2, c + w2);

    // 黒の中で白の左上が動ける範囲の最大値。転置すると縦にも同じ窓処理が使える。
    auto horizontal = row_maxima(white, w1 - w2 + 1);
    auto erased = row_maxima(horizontal.transpose(), h1 - h2 + 1).transpose();
    long ans = 0;
    for (int r = 0; r < erased.h(); ++r)
        for (int c = 0; c < erased.w(); ++c)
            ans = std::max(ans, sum.sum(r, c, r + h1, c + w1) - erased(r, c));
    std::cout << ans << '\n';
}
