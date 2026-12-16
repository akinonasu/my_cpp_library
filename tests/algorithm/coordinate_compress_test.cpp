#include "algorithm/coordinate_compress.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <set>
#include <string>
#include <vector>

template <class T>
void check(const std::vector<T>& a) {
    auto [rank, values] = coordinate_compress(a);
    std::set<T> distinct(a.begin(), a.end());
    assert(values == std::vector<T>(distinct.begin(), distinct.end()));
    assert(rank.size() == a.size());
    for (int i = 0; i < int(a.size()); ++i) {
        assert(0 <= rank[i] && rank[i] < int(values.size()));
        assert(values[rank[i]] == a[i]);
    }
}

struct Key {
    const int x, id;
    bool operator<(const Key& other) const { return x < other.x; }
};

int main() {
    check<int>({});
    check<int>({42});
    check<long>({LONG_MAX, LONG_MIN, 0, LONG_MAX, LONG_MIN});
    check<std::string>({"abc", "", "aba", "abc", "a", ""});
    check<bool>({true, false, true});

    // == や代入を使わず、id が違っても比較で同値なら同じ順位にする。
    auto [rank, values] = coordinate_compress<Key>({{5, 0}, {-2, 1}, {5, 2}, {1, 3}});
    assert((rank == std::vector<int>{2, 0, 2, 1}));
    assert(values.size() == 3 && values[0].x == -2 && values[1].x == 1 && values[2].x == 5);

    std::mt19937 rng(213);
    for (int t = 0; t < 2000; ++t) {
        std::vector<int> a(rng() % 100);
        for (int& x : a) x = int(rng() % (1 + t % 50)) - 25;
        check(a);
    }

    int n = 200000;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = n - i;
    check(a);
    check(std::vector<int>(n, 7));
}
