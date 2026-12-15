#include "data_structure/dynamic_range_majority.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <sstream>
#include <vector>

struct Key {
    int x, tag;
    bool operator<(const Key& other) const { return x < other.x; }
};

int main() {
    const DynamicRangeMajority<int> empty({});
    assert(empty.size() == 0 && empty.query(0, 0) == -1);
    DynamicRangeMajority<long> a({LONG_MIN, LONG_MAX, LONG_MAX, -1});
    assert(a.query(0, 4) == -1 && a.query(0, 3) == 1);
    a.set(0, LONG_MAX);
    assert(a.query(0, 4) == 0 && a.get(0) == LONG_MAX);
    a.set(3, LONG_MIN);
    assert(a.query(3, 4) == 3 && a.get(3) == LONG_MIN);
    DynamicRangeMajority<Key> b({{2, 1}, {1, 2}, {2, 3}});
    assert(b.query(0, 3) == 0);
    b.set(0, {2, 4});
    assert(b.query(0, 3) == 0 && b.get(0).tag == 4);

    // 3 種類の長さ 0～8 の全列に一点更新で遷移し、全区間を直接数えて照合する。
    for (int n = 0, limit = 1; n <= 8; ++n, limit *= 3) {
        std::vector<int> v(n);
        DynamicRangeMajority rm(v);
        assert(rm.size() == n);
        for (int code = 0; code < limit; ++code) {
            int k = code;
            for (int i = 0; i < n; ++i) {
                if (v[i] != k % 3) rm.set(i, v[i] = k % 3);
                k /= 3;
            }
            for (int l = 0; l <= n; ++l) {
                for (int r = l; r <= n; ++r) {
                    int want = -1;
                    for (int i = l; i < r; ++i) {
                        if (std::count(v.begin() + l, v.begin() + r, v[i]) > (r - l) / 2) {
                            want = i;
                            break;
                        }
                    }
                    assert(rm.query(l, r) == want);
                }
            }
        }
    }

    // B 木が分割・併合される大きさで、初期列にない値も追加する。
    std::mt19937 rng(39);
    constexpr int n = 2003;
    std::vector<int> v(n);
    DynamicRangeMajority rm(v);
    for (int t = 0; t < 10000; ++t) {
        int p = rng() % n, x = rng() % 2 ? 0 : 1 + rng() % n;
        rm.set(p, x);
        v[p] = x;
        assert(rm.get(p) == x);
        int l = rng() % (n + 1), r = rng() % (n + 1);
        if (l > r) std::swap(l, r);
        std::vector<int> freq(n + 1);
        int want = -1;
        for (int i = l; i < r; ++i) {
            if (++freq[v[i]] > (r - l) / 2) {
                want = int(std::find(v.begin() + l, v.begin() + r, v[i]) - v.begin());
                break;
            }
        }
        assert(rm.query(l, r) == want);
    }

    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    empty.dump();
    DynamicRangeMajority<int> c({3, 3, 3});
    c.set(1, -1);
    c.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[]\n[3 -1 3]\n");
#else
    assert(out.str().empty());
#endif
}
