#include "algorithm/monotone_prefix.hpp"
#include "grid_graph/grid_base.hpp"
#include "grid_graph/prefix_sum_2d.hpp"
#include "math/choose2.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w, k;
    std::cin >> h >> w >> k;
    Grid<int> g(h, w);
    for (int i = 0; i < h; ++i) {
        std::string s;
        std::cin >> s;
        for (int j = 0; j < w; ++j) g(i, j) = s[j] - '0';
    }
    if (h > w) {
        g = g.transpose();
        h = g.h();
        w = g.w();
    }
    PrefixSum2D<int> ps(g);
    long ans = 0;
    std::vector<int> p(w + 1);
    for (int top = 0; top < h; ++top) {
        for (int bottom = top + 1; bottom <= h; ++bottom) {
            for (int c = 0; c <= w; ++c) p[c] = ps.sum(top, 0, bottom, c);
            auto count_le = [&](int bound) -> long {
                if (bound < 0) return 0;
                // 左端は降順、右端は昇順に並べると p[r]-p[l] <= bound は単調。
                return count_monotone_prefix(w, w, [&](int i, int j) {
                    return p[j + 1] - p[w - 1 - i] <= bound;
                }) - choose2(w);  // r <= l の組を除く。
            };
            ans += count_le(k) - count_le(k - 1);
        }
    }
    std::cout << ans << '\n';
}
