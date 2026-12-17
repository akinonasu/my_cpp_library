#include "graph/ordered_label_cut.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using Table = std::vector<std::vector<long>>;
struct Term {
    int u, v;
    Table cost;
};

// ラベルを全列挙し、元の表を直接引いて最適値と全最適解の座標ごとの最小値を求める。
void check(const Table& unary, const std::vector<Term>& pairs, const std::vector<int>& fixed) {
    int n = int(unary.size()), k = int(unary[0].size());
    OrderedLabelCut cut(n, k);
    int count = 1;
    for (int v = 0; v < n; ++v) {
        count *= k;
        cut.add_unary(v, unary[v]);
        if (fixed[v] != -1) cut.fix(v, fixed[v]);
    }
    for (const auto& [u, v, cost] : pairs) cut.add_pair(u, v, cost);

    __int128_t best = std::numeric_limits<__int128_t>::max();
    std::vector<int> x(n), expected(n, k);
    for (int code = 0; code < count; ++code) {
        int a = code;
        bool valid = true;
        __int128_t sum = 0;
        for (int v = 0; v < n; ++v) {
            x[v] = a % k;
            a /= k;
            if (fixed[v] != -1 && x[v] != fixed[v]) valid = false;
            sum += unary[v][x[v]];
        }
        if (!valid) continue;
        for (const auto& [u, v, cost] : pairs) sum += cost[x[u]][x[v]];
        if (sum < best) {
            best = sum;
            expected = x;
        } else if (sum == best) {
            for (int v = 0; v < n; ++v) expected[v] = std::min(expected[v], x[v]);
        }
    }
    auto [value, label] = cut.solve();
    assert(value == best && label == expected);
}

int main() {
    auto [value, label] = OrderedLabelCut(0, 3).solve();
    assert(value == 0 && label.empty());
    check({{-4}, {1}}, {{0, 1, {{-3}}}}, {0, -1});

    OrderedLabelCut cut(2, 3);
    cut.add_pair(0, 1, {{0, 1, 4}, {1, 0, 1}, {4, 1, 0}});
    cut.fix(0, 0);
    cut.add_unary(1, {4, 1, 0});
    cut.dump();
    assert(cut.solve() == std::make_pair(__int128_t(2), std::vector<int>{0, 1}));
    cut.add_unary(1, {0, 0, -5});
    assert(cut.solve() == std::make_pair(__int128_t(-1), std::vector<int>{0, 2}));

    // 2 × 2 の各要素が -2～2 の Monge 表と端点の固定方法を全列挙。
    for (int code = 0; code < 625; ++code) {
        int x = code;
        Table c(2, std::vector<long>(2));
        for (auto& row : c) {
            for (auto& a : row) {
                a = x % 5 - 2;
                x /= 5;
            }
        }
        if (c[0][0] + c[1][1] > c[0][1] + c[1][0]) continue;
        for (int u = -1; u <= 1; ++u) {
            for (int v = -1; v <= 1; ++v) check({{0, 0}, {0, 0}}, {{0, 1, c}}, {u, v});
        }
    }

    std::mt19937 rng(347);
    for (int trial = 0; trial < 1000; ++trial) {
        int n = 1 + int(rng() % 5), k = 1 + int(rng() % 4);
        Table unary(n, std::vector<long>(k));
        std::vector<int> fixed(n, -1);
        for (int v = 0; v < n; ++v) {
            if (rng() % 4 == 0) fixed[v] = int(rng() % k);
            for (auto& a : unary[v]) a = long(rng() % 31) - 15;
        }
        // 各行の横差分を上から下に非増加にし、非対称・多重辺・自己ループも含める。
        std::vector<Term> pairs;
        for (int m = int(rng() % 10); m > 0; --m) {
            Table c(k, std::vector<long>(k));
            for (auto& row : c) row[0] = long(rng() % 17) - 8;
            for (int j = 1; j < k; ++j) {
                long diff = rng() % 10;
                for (int i = 0; i < k; ++i) {
                    diff -= rng() % 4;
                    c[i][j] = c[i][j - 1] + diff;
                }
            }
            pairs.push_back({int(rng() % n), int(rng() % n), c});
        }
        check(unary, pairs, fixed);
    }

    constexpr long hi = std::numeric_limits<long>::max(), lo = std::numeric_limits<long>::min();
    check({{hi, hi}, {hi, hi}}, {{0, 1, {{hi, hi}, {hi, hi}}}}, {-1, -1});
    check({{lo, hi}, {hi, lo}}, {}, {-1, -1});
    check({{0, 0}, {0, 0}}, {{0, 1, {{0, 0}, {hi, lo}}}}, {-1, -1});
    check({{0, 0}, {0, 0}}, {{0, 1, {{0, 0}, {hi - 1, 0}}}}, {1, 0});

    // 固定条件を破るカットと同じ容量に達したときは、偽の復元結果を返さない。
    OrderedLabelCut overflow(2, 2);
    overflow.fix(0, 1);
    overflow.fix(1, 0);
    overflow.add_pair(0, 1, {{0, 0}, {hi, 0}});
    try {
        overflow.solve();
        assert(false);
    } catch (const std::overflow_error&) {
    }
}
