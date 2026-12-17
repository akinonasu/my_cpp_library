#include "data_structure/distinct_top_k.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <compare>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "data_structure/segtree/segtree.hpp"

template <int K>
void check(std::mt19937& rng) {
    using Top = monoid::DistinctTopK<K>;
    using Entry = typename Top::Entry;
    static_assert(Top::commutative);
    for (int rep = 0; rep < 2000; ++rep) {
        Top a, b, c;
        std::map<int, long> best;
        for (Top* part : {&a, &b, &c}) {
            int n = int(rng() % 16);
            for (int i = 0; i < n; ++i) {
                int key = int(rng() % 13) - 6;
                long value = int(rng() % 7) - 4;
                part->add(key, value);
                if (!best.contains(key) || best[key] < value) best[key] = value;
            }
        }
        std::vector<Entry> expected(best.begin(), best.end());
        std::stable_sort(expected.begin(), expected.end(), [](Entry x, Entry y) { return x.second > y.second; });
        if (int(expected.size()) > K) expected.resize(K);
        auto verify = [&](const Top& t) {
            assert(t.size() == int(expected.size()));
            assert(std::equal(t.begin(), t.end(), expected.begin(), expected.end()));
            for (int i = 0; i < t.size(); ++i) assert(t[i] == expected[i]);
        };
        Top all = Top::op(Top::op(a, b), c);
        verify(all);
        verify(Top::op(a, Top::op(b, c)));
        verify(Top::op(c, Top::op(b, a)));
        verify(Top::op(all, Top::e()));
        verify(Top::op(Top::e(), all));
        verify(Top::op(all, all));
    }
}

struct Hidden {
    int x = 0;
    explicit Hidden() = default;
    Hidden(int value) : x(value) {}
    auto operator<=>(const Hidden&) const = default;
};

int main() {
    using Top = monoid::DistinctTopK<2>;
    Top t;
    assert(t.size() == 0 && t.begin() == t.end());
    t.add(3, LONG_MIN);
    t.add(2, LONG_MIN);
    t.add(1, LONG_MIN);
    assert(t.size() == 2 && t[0].first == 1 && t[1].first == 2);
    t.add(2, LONG_MAX);
    t.add(2, -1);
    t.add(1, LONG_MAX);
    assert(t[0] == Top::Entry(1, LONG_MAX) && t[1] == Top::Entry(2, LONG_MAX));

    MonoidSegTree<Top> seg({{2, 1}, {2, 7}, {1, 7}, {3, 8}});
    assert(seg.prod(3, 3).size() == 0 && seg.prod(0, 2).size() == 1);
    assert(seg.all_prod()[1] == Top::Entry(1, 7));
    seg.set(1, {2, 9});
    assert(seg.prod(0, 3)[0] == Top::Entry(2, 9));
    seg.set(1, {});
    assert(seg.prod(0, 3)[1] == Top::Entry(2, 1));

    std::mt19937 rng(447);
    check<1>(rng);
    check<2>(rng);
    check<4>(rng);
    check<8>(rng);

    monoid::DistinctTopK<2, int, std::string> names("B", 7);
    names.add("A", 7);
    names.add("A", 9);
    monoid::DistinctTopK<1, Hidden> hidden(4, {3});
    hidden.add(1, {5});
    assert(hidden[0].second.x == 5);
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    Top{}.dump();
    names.dump();
    hidden.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[]\n[(A, 9) (B, 7)]\nDistinctTopK (size=1)\n");
#else
    assert(out.str().empty());
#endif
}
