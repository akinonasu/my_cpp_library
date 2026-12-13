#include "algorithm/range_query/range_distinct_with_updates.hpp"
#include <cassert>
#include <climits>
#include <random>
#include <set>
#include <string>
#include <vector>

template <class T>
void check(std::vector<T> a, const std::vector<RangeDistinctEvent<T>>& events) {
    auto ans = range_distinct_with_updates(a, events);
    std::vector<int> expected;
    for (const auto& e : events) {
        if (e.r == -1) a[e.l] = e.value;
        else {
            std::set<T> s(a.begin() + e.l, a.begin() + e.r);
            expected.push_back(int(s.size()));
        }
    }
    assert(ans == expected);
}

struct Key {
    int x;
    bool operator<(const Key& other) const { return x < other.x; }
};

int main() {
    using E = RangeDistinctEvent<long>;
    check<long>({}, {});
    check<long>({}, {E::query(0, 0), E::query(0, 0)});
    check<long>({7}, {E::set(0, 9), E::set(0, 9)});
    check<long>({1, 3, 1}, {E::query(0, 3), E::query(0, 1), E::query(2, 3)});
    check<long>({LONG_MAX, LONG_MIN, LONG_MAX}, {
        E::query(0, 3), E::set(0, LONG_MIN), E::query(0, 2), E::set(0, LONG_MIN),
        E::set(2, LONG_MIN), E::query(0, 3), E::set(0, -1), E::query(1, 3),
        E::set(2, LONG_MAX), E::query(0, 3), E::query(3, 3)
    });
    using S = RangeDistinctEvent<std::string>;
    check<std::string>({"a", ""}, {S::query(0, 2), S::set(0, ""), S::query(0, 2)});
    using K = RangeDistinctEvent<Key>;
    check<Key>({{1}, {2}}, {K::set(0, {2}), K::query(0, 2)});
    using B = RangeDistinctEvent<bool>;
    check<bool>({false, true}, {B::set(0, true), B::query(0, 2)});

    // 同じ位置への代入、ブロックをまたぐ時刻の巻き戻しを含めて照合。
    std::mt19937 rng(72801);
    for (int trial = 0; trial < 500; ++trial) {
        int n = 1 + int(rng() % 80);
        std::vector<long> a(n);
        for (auto& x : a) x = long(rng() % 10) - 5;
        std::vector<E> events;
        for (int i = 0; i < 240; ++i) {
            if (rng() % 2) {
                int p = trial % 5 == 0 ? 0 : int(rng() % n);
                events.push_back(E::set(p, long(rng() % 21) - 10));
            } else {
                int l = int(rng() % (n + 1)), r = int(rng() % (n + 1));
                if (l > r) std::swap(l, r);
                events.push_back(E::query(l, r));
            }
        }
        check(a, events);
    }
}
