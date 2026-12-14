#include "data_structure/ordered_set/gap_components.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdint>
#include <iostream>
#include <random>
#include <set>
#include <sstream>
#include <vector>

// 距離が k 以下の全点対を辺とするグラフを BFS し、両端と点数を検証する。
void check(const GapComponents& points, const std::set<long>& active, long x, long k) {
    std::vector<long> queue{x};
    std::set<long> seen{x};
    for (int i = 0; i < int(queue.size()); ++i) {
        for (long y : active) {
            __int128_t d = __int128_t(y) - queue[i];
            if (-k <= d && d <= k && seen.insert(y).second) queue.push_back(y);
        }
    }
    auto [left, right, size] = points.component(x, k);
    assert(left == *seen.begin() && right == *seen.rbegin() && size == int(seen.size()));
}

int main() {
    GapComponents empty({});
    assert(!empty.insert(0) && !empty.erase(0) && !empty.contains(0) && empty.size() == 0);
    GapComponents points({3, 10, 7, 7, 9});
    points.insert(3);
    points.insert(10);
    assert(points.component(3, 5).size == 1);
    points.insert(7);
    assert(points.component(3, 5).size == 3);
    assert(points.component(3, 3).size == 1);
    assert(points.component(7, 3).right == 10);
    points.erase(7);
    assert(points.component(10, 5).left == 10);

    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    empty.dump();
    points.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[]\n[3 10]\n");
#else
    assert(out.str().empty());
#endif

    std::vector<long> xs{LONG_MIN, LONG_MIN + 1, -7, -5, -3, -1, 0, 2, 3, 17, LONG_MAX - 1, LONG_MAX};
    GapComponents g(xs);
    std::set<long> active;
    std::mt19937 rng(356);
    const std::vector<long> gaps{0, 1, 2, 3, 5, 10, 14, LONG_MAX - 1, LONG_MAX};
    for (int i = 0; i < 4000; ++i) {
        long x = xs[rng() % xs.size()];
        if (rng() % 2)
            assert(g.insert(x) == active.insert(x).second);
        else
            assert(g.erase(x) == bool(active.erase(x)));
        assert(g.size() == int(active.size()));
        assert(g.contains(x) == active.contains(x));
        long k = gaps[rng() % gaps.size()];
        for (long v : active) check(g, active, v, k);
    }
}
