#include "data_structure/segtree/sparse_segtree.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <map>
#include <random>
#include <string>
#include <vector>

using Sum = SparseSegTree<long, [](long a, long b) { return a + b; }, [] { return 0L; }>;
using Words = SparseSegTree<std::string, [](const auto& a, const auto& b) { return a + b; },
                           [] { return std::string{}; }>;

int main() {
    const __int128_t end = __int128_t(LONG_MAX) + 1;
    Sum empty(2, 2);
    assert(empty.prod(2, 2) == 0 && empty.all_prod() == 0);
    Sum single(LONG_MAX, end);
    single.set(LONG_MAX, 3);
    single.set(LONG_MAX, 9);
    assert(single.prod(end, end) == 0 && single.get(LONG_MAX) == 9);
    assert(single.prod(LONG_MAX, end) == 9);

    Words t;
    assert(t.prod(LONG_MIN, end).empty() && t.get(LONG_MAX).empty());
    t.set(LONG_MAX, "d");
    t.set(-1, "b");
    t.set(0, "c");
    t.set(LONG_MIN, "a");
    assert(t.all_prod() == "abcd" && t.prod(LONG_MIN, 0) == "ab");
    assert(t.prod(LONG_MIN + 1, LONG_MAX) == "bc" && t.prod(0, end) == "cd");
    t.dump();

    // 非可換な積、上書き、空区間を含む全区間。
    std::mt19937_64 rng(1729);
    for (int n = 1; n <= 23; ++n) {
        Words s(-12, n - 12);
        std::vector<std::string> a(n);
        for (int q = 0; q < 100; ++q) {
            int p = rng() % n;
            a[p] = rng() % 4 ? std::string(1, char('a' + rng() % 26)) : "";
            s.set(p - 12, a[p]);
            for (int l = 0; l <= n; ++l) {
                std::string ans;
                for (int r = l; r <= n; ++r) {
                    assert(s.prod(l - 12, r - 12) == ans);
                    if (r < n) ans += a[r];
                }
                if (!l) assert(s.all_prod() == ans);
                if (l < n) assert(s.get(l - 12) == a[l]);
            }
        }
    }

    // long 全域の両端、その隣、乱数座標を混ぜ、順序付き map で照合。
    std::vector<long> pos{LONG_MIN, LONG_MIN + 1, -1, 0, 1, LONG_MAX - 1, LONG_MAX};
    for (int i = 0; i < 200; ++i) pos.push_back(long(rng()));
    auto coord = [&] { return pos[rng() % pos.size()]; };
    std::map<long, long> ref;
    Sum full;
    for (int i = 0; i < 10000; ++i) {
        long p = coord(), value = long(rng() % 101) - 50;
        full.set(p, value);
        ref[p] = value;
        __int128_t l = coord(), r = coord();
        if (l > r) std::swap(l, r);
        r += rng() % 2;
        long sum = 0, total = 0;
        for (auto [x, y] : ref) {
            if (l <= x && x < r) sum += y;
            total += y;
        }
        assert(full.get(p) == value && full.prod(l, r) == sum && full.all_prod() == total);
    }

    // 片側に偏る順番で多数の点を追加しても、深さは座標幅の対数に収まる。
    Sum sorted;
    for (int i = 0; i < 100000; ++i) sorted.set(LONG_MIN + i, i);
    assert(sorted.prod(LONG_MIN, LONG_MIN + 100000) == 99999L * 100000 / 2);
}
