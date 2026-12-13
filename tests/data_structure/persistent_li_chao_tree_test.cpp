#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <sstream>
#include <utility>
#include <vector>
#include "data_structure/convex_hull_trick/persistent_li_chao_tree.hpp"

int main() {
    PersistentLiChaoTree empty({});
    int v = empty.add_line(0, 1, 2);
    assert(empty.size() == 0 && v == 1 && !empty.query(v, 0).first);
    PersistentLiChaoTree t({4, 0, -2, 0});
    int a = t.add_line(0, 2, 3);
    int b = t.add_line(a, -1, 0);
    int c = t.add_segment(a, -1, 4, 0, -5);
    int d = t.add_segment(0, 0, 0, 7, 8);
    int e = t.add_segment(d, -2, 4, 1, 0);
    assert(t.size() == 3 && t.versions() == 6);
    assert(!t.query(0, 0).first && !t.query(c, 1).first && !t.query(d, 0).first);
    assert(t.query(a, 0).second == 3 && t.query(b, 0).second == 0);
    assert(t.query(c, 0).second == -5 && t.query(c, 4).second == 11);
    assert(t.query(e, -2).first && !t.query(e, 4).first);
    std::ostringstream dump;
    auto buf = std::cerr.rdbuf(dump.rdbuf());
    t.dump();
    std::cerr.rdbuf(buf);
#ifdef LOCAL
    assert(dump.str() == "-2 -2\n0 0\n4 INF\n");
#else
    assert(dump.str().empty());
#endif

    using Answer = std::pair<bool, __int128_t>;
    std::mt19937_64 rng(813);
    for (int n = 1; n <= 36; ++n) {
        auto value = [&]() -> long {
            switch (rng() % 6) {
            case 0:
                return LONG_MIN;
            case 1:
                return LONG_MAX;
            default:
                return long(rng() % 101) - 50;
            }
        };
        std::vector<long> xs(n);
        for (long& x : xs) x = value();
        PersistentLiChaoTree lines(xs);
        std::vector<std::vector<Answer>> truth(1, std::vector<Answer>(n));
        for (int i = 1; i <= 400; ++i) {
            int from = rng() % 3 ? i - 1 : int(rng() % i);
            auto ans = truth[from];
            long slope = value(), intercept = value();
            long l = value(), r = value();
            if (l > r) std::swap(l, r);
            bool segment = rng() % 2;
            int next = segment ? lines.add_segment(from, l, r, slope, intercept)
                               : lines.add_line(from, slope, intercept);
            assert(next == i && lines.versions() == i + 1);
            for (int j = 0; j < n; ++j) {
                if (segment && !(l <= xs[j] && xs[j] < r)) continue;
                auto y = __int128_t(slope) * xs[j] + intercept;
                if (!ans[j].first || y < ans[j].second) ans[j] = {true, y};
            }
            truth.push_back(ans);
        }
        for (int i = 0; i < lines.versions(); ++i)
            for (int j = 0; j < n; ++j)
                assert(lines.query(i, xs[j]) == truth[i][j]);
    }

    PersistentLiChaoTree extreme({LONG_MIN, LONG_MAX});
    int wide = extreme.add_line(0, LONG_MIN, LONG_MIN);
    assert(extreme.query(wide, LONG_MIN).second == (__int128_t(1) << 126) + LONG_MIN);
    assert(extreme.query(wide, LONG_MAX).second == -(__int128_t(1) << 126));
    std::vector<long> xs(50000);
    for (int i = 0; i < int(xs.size()); ++i) xs[i] = i;
    PersistentLiChaoTree large(xs);
    for (int i = 0; i < int(xs.size()); ++i) large.add_line(i, -2L * i, long(i) * i);
    for (long x : xs) assert(large.query(int(x + 1), x).second == -x * x);
}
