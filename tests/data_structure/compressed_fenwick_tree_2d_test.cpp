#include "data_structure/compressed_fenwick_tree_2d.hpp"

#include <cassert>
#include <climits>
#include <cstdint>
#include <map>
#include <random>
#include <sstream>
#include <utility>
#include <vector>

using Point = std::pair<long, long>;

struct Score {
    int count;
    long sum;
    explicit Score() : count(0), sum(0) {}
    Score(int c, long s) : count(c), sum(s) {}
    Score& operator+=(Score b) {
        count += b.count;
        sum += b.sum;
        return *this;
    }
    Score operator-(Score b) const { return {count - b.count, sum - b.sum}; }
};

int main() {
    auto zero = [](long s) { return s == 0; };
    const CompressedFenwickTree2D<> empty({});
    auto none = empty.prefix_search(-5, 3, zero);
    assert(empty.size() == 0 && !none.found && none.prefix == 0);
    assert(empty.sum(0, 0) == 0 && empty.get(0, 0) == 0);

    CompressedFenwickTree2D<> single({{0, 0}, {0, 0}});
    single.add(0, 0, 5);
    single.add(0, 0, -2);
    assert(single.size() == 1 && single.get(0, 0) == 3 && single.get(1, 0) == 0);
    assert(!single.prefix_search(0, 0, zero).found && !single.prefix_search(-1, 0, zero).found);
    auto first = single.prefix_search(0, 1, zero);
    assert(first.found && first.point == Point(0, 0) && first.prefix == 0);

    // 同じ x の中でも y で区別し、累積和の判定に使わない個数も直前まで返す。
    CompressedFenwickTree2D<Score> tree({{2, 5}, {2, 3}, {2, -1}, {2, 3}});
    tree.set(2, -1, {1, 8});
    tree.set(2, 3, {1, 8});
    tree.set(2, 5, {1, 8});
    auto small = [](Score s) { return s.sum < 16; };
    auto blank = tree.prefix_search(0, 0, small);
    assert(!blank.found && blank.prefix.sum == 0 && blank.prefix.count == 0);
    auto b = tree.prefix_search(0, 6, small);
    assert(b.found && b.point == Point(2, 5) && b.prefix.sum == 8 && b.prefix.count == 1);
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    single.dump();
    tree.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "(0,0) 3\n(2,-1)\n(2,3)\n(2,5)\n");
#else
    assert(out.str().empty());
#endif

    constexpr __int128_t end = __int128_t(LONG_MAX) + 1;
    CompressedFenwickTree2D<> edges({{LONG_MAX, LONG_MAX}, {LONG_MIN, LONG_MIN}});
    edges.set(LONG_MIN, LONG_MIN, LONG_MAX - 1);
    edges.set(LONG_MAX, LONG_MAX, 1);
    auto last = edges.prefix_search(LONG_MIN, end, [](long s) { return s < LONG_MAX; });
    assert(last.found && last.point == Point(LONG_MAX, LONG_MAX) && last.prefix == LONG_MAX - 1);
    auto all = edges.prefix_search(LONG_MIN, LONG_MAX, [](long) { return true; });
    assert(!all.found && all.prefix == LONG_MAX - 1);

    std::mt19937 rng(467);
    auto draw = [&](int n) { return int(rng() % n); };
    for (int n = 1; n <= 100; ++n) {
        std::vector<Point> points;
        std::map<Point, long> ref;
        for (int i = 0; i < n; ++i) {
            points.emplace_back(draw(13) - 6, draw(15) - 7);
            ref[points.back()] = 0;
        }
        CompressedFenwickTree2D<> bit(points);
        assert(bit.size() == int(ref.size()));
        for (int step = 0; step < 500; ++step) {
            auto p = points[draw(n)];
            auto [x, y] = p;
            long v = draw(10);
            if (step % 2)
                bit.set(x, y, v);
            else
                bit.add(x, y, v - ref[p]);
            ref[p] = v;
            assert(bit.get(x, y) == v);

            int x1 = draw(17) - 8, x2 = draw(17) - 8, y1 = draw(19) - 9, y2 = draw(19) - 9;
            if (x1 > x2) std::swap(x1, x2);
            if (y1 > y2) std::swap(y1, y2);
            int k = 1 + draw(n + 1);
            auto ans = bit.prefix_search(y1, y2, [k](long s) { return s < k; });
            long prefix = 0, rect = 0;
            bool found = false;
            for (auto [point, value] : ref) {
                if (point.second < y1 || point.second >= y2) continue;
                if (x1 <= point.first && point.first < x2) rect += value;
                if (found) continue;
                if (prefix + value >= k) {
                    assert(ans.point == point);
                    found = true;
                } else {
                    prefix += value;
                }
            }
            assert(ans.found == found && ans.prefix == prefix);
            assert(bit.sum(x1, y1, x2, y2) == rect);
        }
    }
}
