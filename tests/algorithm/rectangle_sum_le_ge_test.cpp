#include "algorithm/plane_sweap.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

struct WeightedPoint {
    long x, y, w;
};

struct Query {
    long xl, xr, yl, yr;
    bool le_ge;
};

void check(const std::vector<WeightedPoint>& points, const std::vector<Query>& queries) {
    RectangleSum<long> rs;
    for (auto [x, y, w] : points) rs.add_point(x, y, w);
    std::vector<long> expected;
    for (auto [xl, xr, yl, yr, le_ge] : queries) {
        int id = le_ge ? rs.add_query_le_ge(xr, yl) : rs.add_query(xl, xr, yl, yr);
        assert(id == int(expected.size()));
        long ans = 0;
        for (auto [x, y, w] : points) {
            bool inside = le_ge ? x <= xr && y >= yl : xl <= x && x < xr && yl <= y && y < yr;
            if (inside) ans += w;
        }
        expected.push_back(ans);
    }
    assert(rs.solve() == expected);
    assert(rs.solve() == expected);
}

int main() {
    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();

    RectangleSum<long> rs;
    assert(rs.solve().empty());
    assert(rs.add_query_le_ge(hi, lo) == 0);
    assert(rs.add_query(lo, hi, lo, hi) == 1);
    assert((rs.solve() == std::vector<long>{0, 0}));
    rs.add_point(-1, 0, 7);
    rs.add_point(0, 0, 2);
    rs.add_point(0, 1, 3);

    // 同一 x の半開端点（上下限両方）と閉区間の上限が混在する。
    assert(rs.add_query_le_ge(0, 0) == 2);
    assert(rs.add_query(-1, 0, 0, 2) == 3);
    assert(rs.add_query(0, 1, 0, 2) == 4);
    assert(rs.add_query_le_ge(0, 1) == 5);
    assert((rs.solve() == std::vector<long>{12, 12, 12, 7, 5, 3}));
    rs.add_point(0, 1, -1);
    rs.add_point(hi, hi, 100);
    rs.add_point(lo, lo, 23);
    assert(rs.add_query_le_ge(hi, hi) == 6);
    assert(rs.add_query_le_ge(lo, lo) == 7);
    assert(rs.add_query_le_ge(hi, lo) == 8);
    assert(rs.add_query(hi, hi, lo, hi) == 9);  // 空区間も ID を持つ。
    assert((rs.solve() == std::vector<long>{134, 34, 11, 7, 4, 2, 100, 23, 134, 0}));
    rs.dump();

    // 重み型は座標型と独立。long に収まらない和にも対応する。
    RectangleSum<__int128_t> wide;
    __int128_t w = __int128_t(1) << 80;
    wide.add_point(lo, hi, w);
    wide.add_point(hi, hi, w);
    wide.add_point(0, 0, -w);
    wide.add_query_le_ge(hi, hi);
    wide.add_query_le_ge(hi, lo);
    wide.add_query(lo, hi, lo, hi);
    assert((wide.solve() == std::vector<__int128_t>{2 * w, w, -w}));
    wide.dump();

    // 3×3 の全点配置と、各しきい値・矩形端点を直接走査で照合する。
    std::vector<Query> queries;
    for (long x = -2; x <= 2; ++x)
        for (long y = -2; y <= 2; ++y) queries.push_back({0, x, y, 0, true});
    for (long xl = -2; xl <= 2; ++xl)
        for (long xr = xl; xr <= 2; ++xr)
            for (long yl = -2; yl <= 2; ++yl)
                for (long yr = yl; yr <= 2; ++yr) queries.push_back({xl, xr, yl, yr, false});
    for (int mask = 0; mask < 512; ++mask) {
        std::vector<WeightedPoint> points;
        for (int i = 0; i < 9; ++i)
            if ((mask >> i) & 1) points.push_back({i / 3 - 1, i % 3 - 1, i - 4});
        check(points, queries);
    }

    // 端点の極値・重複・負座標・ランダムな登録順を含む。
    std::mt19937 rng(489231);
    constexpr std::array<long, 12> coords{lo, lo + 1, -1'000'000'000, -100, -2, -1, 0, 1, 2, 1'000'000'000, hi - 1, hi};
    auto coord = [&] { return coords[rng() % coords.size()]; };
    for (int t = 0; t < 1000; ++t) {
        int n = int(rng() % 61), q = int(rng() % 101);
        std::vector<WeightedPoint> points(n);
        for (auto& p : points) p = {coord(), coord(), long(rng() % 2001) - 1000};
        std::vector<Query> qs;
        for (int i = 0; i < q; ++i) {
            long a = coord(), b = coord(), c = coord(), d = coord();
            if (rng() % 2)
                qs.push_back({0, a, c, 0, true});
            else
                qs.push_back({std::min(a, b), std::max(a, b), std::min(c, d), std::max(c, d), false});
        }
        check(points, qs);
    }

    // 点・クエリともに 20 万、各 x で2種類のイベントが交差する最大級のケース。
    constexpr int n = 200'000;
    RectangleSum<long> large;
    for (int i = 0; i < n; ++i) large.add_point(i / 2, i);
    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0)
            large.add_query_le_ge(i / 2, i);
        else
            large.add_query(i / 2, i / 2 + 1, 0, n);
    }
    auto ans = large.solve();
    assert(int(ans.size()) == n);
    for (long x : ans) assert(x == 2);
}
