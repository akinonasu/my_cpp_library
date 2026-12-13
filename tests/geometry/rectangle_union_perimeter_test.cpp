#include "geometry/sweep/rectangle_union_perimeter.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <cstdint>
#include <random>
#include <vector>

using Box = std::array<long, 4>;

// 圧縮した各マスの四辺について、隣のマスが覆われていなければ加算する。
__int128_t brute(const std::vector<Box>& boxes) {
    std::vector<long> xs, ys;
    for (auto [xl, xr, yl, yr] : boxes) {
        xs.push_back(xl);
        xs.push_back(xr);
        ys.push_back(yl);
        ys.push_back(yr);
    }
    for (auto* v : {&xs, &ys}) {
        std::sort(v->begin(), v->end());
        v->erase(std::unique(v->begin(), v->end()), v->end());
    }
    int n = int(xs.size()), m = int(ys.size());
    std::vector<std::vector<bool>> inside(n + 1, std::vector<bool>(m + 1));
    for (int i = 1; i < n; ++i)
        for (int j = 1; j < m; ++j)
            for (auto [xl, xr, yl, yr] : boxes)
                if (xl <= xs[i - 1] && xs[i] <= xr && yl <= ys[j - 1] && ys[j] <= yr)
                    inside[i][j] = true;
    __int128_t result = 0;
    for (int i = 1; i < n; ++i) {
        for (int j = 1; j < m; ++j) {
            if (!inside[i][j]) continue;
            for (int d : {-1, 1}) {
                if (!inside[i + d][j]) result += __int128_t(ys[j]) - ys[j - 1];
                if (!inside[i][j + d]) result += __int128_t(xs[i]) - xs[i - 1];
            }
        }
    }
    return result;
}

int main() {
    assert(rectangle_union_perimeter({}) == 0);
    assert(rectangle_union_perimeter({{0, 0, 1, 3}, {0, 4, 1, 1}}) == 0);
    assert(rectangle_union_perimeter({{0, 2, 0, 2}, {2, 4, 0, 2}, {2, 4, 0, 2}}) == 12);
    assert(rectangle_union_perimeter({{0, 1, 0, 1}, {1, 2, 1, 2}}) == 8);
    assert(rectangle_union_perimeter({{0, 3, 0, 1}, {0, 3, 2, 3}, {0, 1, 1, 2}, {2, 3, 1, 2}}) == 16);
    assert(rectangle_union_perimeter({{LONG_MIN, LONG_MAX, LONG_MIN, LONG_MAX}})
           == 4 * (__int128_t(LONG_MAX) - LONG_MIN));
    std::mt19937_64 rng(5097);
    const long coord[] = {LONG_MIN, LONG_MIN + 1, -1, 0, 1, LONG_MAX - 1, LONG_MAX};
    for (int rep = 0; rep < 5000; ++rep) {
        std::vector<Box> boxes(rng() % 14);
        for (auto& b : boxes) {
            for (auto& x : b) x = rep % 2 ? long(rng() % 15) - 7 : coord[rng() % 7];
            if (b[0] > b[1]) std::swap(b[0], b[1]);
            if (b[2] > b[3]) std::swap(b[2], b[3]);
        }
        assert(rectangle_union_perimeter(boxes) == brute(boxes));
    }
}
