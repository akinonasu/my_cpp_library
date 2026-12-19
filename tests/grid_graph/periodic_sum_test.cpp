#include "grid_graph/prefix_sum_2d.hpp"

#include <cassert>
#include <limits>
#include <vector>

int main() {
    // 2×2 の符号付きタイルを全列挙。両軸の周期端・原点・空区間をまたぐ全矩形を直接数える。
    for (int mask = 0; mask < 81; ++mask) {
        int x = mask;
        std::vector a(2, std::vector<int>(2));
        for (auto& row : a) {
            for (int& v : row) {
                v = x % 3 - 1;
                x /= 3;
            }
        }
        PrefixSum2D<int> tile(a);
        for (int t = -3; t <= 4; ++t) {
            for (int b = t; b <= 4; ++b) {
                for (int l = -3; l <= 4; ++l) {
                    for (int r = l; r <= 4; ++r) {
                        int want = 0;
                        for (int i = t; i < b; ++i)
                            for (int j = l; j < r; ++j) want += a[(i + 4) % 2][(j + 4) % 2];
                        assert(tile.periodic_sum(t, l, b, r) == want);
                    }
                }
            }
        }
    }
    const long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    using Board = std::vector<std::vector<long>>;
    PrefixSum2D<long> tiny(Board{{lo}});
    assert(tiny.periodic_sum(hi - 1, lo, hi, lo + 1) == lo);
    assert(tiny.periodic_sum(lo, hi, hi, hi) == 0);

    PrefixSum2D<long> stripes(Board{{-hi, hi}});
    // 幅は 2^64−1。各組は相殺し、偶数列の 1 マスだけが残る。
    assert(stripes.periodic_sum(-3, lo, -2, hi) == -hi);
    // タイル内の矩形和や差が long に収まらなくても最後に収まればよい。
    PrefixSum2D<long> extreme(Board{{-hi, hi, hi, -hi, -hi}});
    assert(extreme.periodic_sum(0, 1, 1, 8) == hi);
    PrefixSum2D<long> corners(Board{{0, -1}, {hi, 1}});
    assert(corners.periodic_sum(1, 1, 2, 2) == 1);

    // 完全周期の負の寄与と残り 1 列の正の寄与が、それぞれ long を超えて相殺する。
    assert(extreme.periodic_sum(-1000000000L, 1, 1000000001L, 7) == 0);
}
