#include "graph/tree/cartesian_tree.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <vector>

template <class T>
void check(const std::vector<T>& a) {
    auto t = cartesian_tree(a);
    int n = int(a.size());
    assert(int(t.parent.size()) == n && int(t.left.size()) == n && int(t.right.size()) == n);
    auto rec = [&](auto& self, int l, int r, int p) -> int {
        if (l == r) return -1;
        int i = int(std::min_element(a.begin() + l, a.begin() + r) - a.begin());
        assert(t.parent[i] == p);
        assert(t.left[i] == self(self, l, i, i));
        assert(t.right[i] == self(self, i + 1, r, i));
        return i;
    };
    assert(t.root == rec(rec, 0, n, -1));
}

struct Key {
    long value;
    bool operator<(const Key& b) const { return value < b.value; }
};

int main() {
    for (int n = 0, ways = 1; n <= 9; ++n, ways *= 3) {
        for (int code = 0; code < ways; ++code) {
            std::vector<int> a(n);
            int v = code;
            for (int& x : a) {
                x = v % 3;
                v /= 3;
            }
            check(a);
        }
    }
    check<Key>({{LONG_MAX}, {LONG_MIN}, {0}, {LONG_MIN}, {LONG_MAX}});
    check<bool>({true, true, false, true, false});
    constexpr int n = 200000;
    for (int sign : {-1, 0, 1}) {
        std::vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = sign * i;
        auto t = cartesian_tree(a);
        assert(t.root == (sign < 0 ? n - 1 : 0));
        for (int i = 0; i < n; ++i) {
            int next = i + 1 == n ? -1 : i + 1;
            assert(t.parent[i] == (sign < 0 ? next : i - 1));
            assert(t.left[i] == (sign < 0 ? i - 1 : -1));
            assert(t.right[i] == (sign < 0 ? -1 : next));
        }
    }
}
