#include "data_structure/ordered_set.hpp"

#include <algorithm>
#include <cassert>
#include <functional>
#include <random>
#include <vector>

struct Key {
    int x;
    bool operator<(const Key& other) const { return x < other.x; }
};

int main() {
    std::mt19937 rng(314);
    for (int n : {0, 1, 32, 5000}) {
        std::vector<int> a(n);
        for (int& x : a) x = int(rng() % 1000);
        OrderedSet distinct(a);
        OrderedMultiset multi(a, std::greater<int>{});
        std::sort(a.begin(), a.end());
        assert(multi.size() == n);
        for (int i = 0; i < n; ++i) assert(multi[i] == a[n - 1 - i]);
        a.erase(std::unique(a.begin(), a.end()), a.end());
        assert(distinct.size() == int(a.size()));
        for (int i = 0; i < distinct.size(); ++i) assert(distinct[i] == a[i]);
        assert(distinct.insert(-1) && distinct[0] == -1);
    }
    OrderedSet<Key> keys(std::vector<Key>{{3}, {1}, {3}});
    assert(keys.size() == 2 && keys[0].x == 1);
    keys.dump();
}
