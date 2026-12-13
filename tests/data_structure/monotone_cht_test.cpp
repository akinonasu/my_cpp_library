#include "data_structure/convex_hull_trick/monotone_cht.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <climits>
#include <functional>
#include <random>
#include <utility>
#include <vector>

using Line = std::pair<long, long>;

void check(MonotoneCHT& cht, const std::vector<Line>& lines, long x) {
    auto [ok, y] = cht.query(x);
    assert(ok == !lines.empty());
    if (!ok) {
        assert(y == 0);
        return;
    }
    __int128_t best = __int128_t(lines[0].first) * x + lines[0].second;
    for (auto [a, b] : lines) best = std::min(best, __int128_t(a) * x + b);
    assert(y == best);
}

int main() {
    MonotoneCHT empty;
    check(empty, {}, LONG_MIN);
    empty.add_line(3, 1);
    empty.add_line(3, 4);
    empty.add_line(3, -1);
    empty.add_line(0, 2);
    empty.add_line(-2, 3);
    empty.dump();
    check(empty, {{3, -1}, {0, 2}, {-2, 3}}, 1);

    // 交点の計算で切片・傾きの差が 64 bit を超える場合を含める。
    const std::vector<long> vals{LONG_MIN, LONG_MIN + 1, -1, 0, 1, LONG_MAX - 1, LONG_MAX};
    for (long a : vals) for (long b : vals) for (long c : vals) {
        MonotoneCHT s;
        std::vector<Line> lines{{LONG_MAX, a}, {LONG_MAX - 1, b}, {LONG_MIN, c}};
        for (auto [m, y] : lines) s.add_line(m, y);
        for (long x : vals) check(s, lines, x);
    }

    std::mt19937_64 gen(5130383);
    for (int t = 0; t < 2000; ++t) {
        auto next = [&]() -> long { return t % 2 ? std::bit_cast<long>(gen()) : long(gen() % 11) - 5; };
        std::vector<long> m(80), xs(80);
        for (long& a : m) a = next();
        for (long& x : xs) x = next();
        std::sort(m.begin(), m.end(), std::greater<>{});
        std::sort(xs.begin(), xs.end());
        MonotoneCHT s;
        std::vector<Line> lines;
        int i = 0;
        for (long x : xs) {
            while (i < int(m.size()) && gen() % 2) {
                long b = next();
                s.add_line(m[i], b);
                lines.emplace_back(m[i++], b);
            }
            check(s, lines, x);
        }
        while (i < int(m.size())) {
            long b = next();
            s.add_line(m[i], b);
            lines.emplace_back(m[i++], b);
        }
        check(s, lines, LONG_MAX);
    }
    MonotoneCHT large;
    constexpr long n = 200000;
    for (long i = 0; i < n; ++i) large.add_line(-2 * i, i * i);
    for (long x = 0; x < n; ++x) assert(large.query(x).second == -x * x);
}
