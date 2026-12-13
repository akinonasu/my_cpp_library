#include "data_structure/segtree/segtree_beats.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

using Wide = __int128_t;

void check(SegTreeBeats& t, const std::vector<long>& a) {
    int n = int(a.size());
    assert(t.size() == n);
    for (int l = 0; l <= n; ++l) {
        Wide ans = 0;
        for (int r = l; r <= n; ++r) {
            if (l < r) ans += a[r - 1];
            assert(t.sum(l, r) == ans);
        }
        if (!l) assert(t.all_prod() == ans);
        if (l < n) assert(t.get(l) == a[l]);
    }
}

int main() {
    SegTreeBeats zero(std::vector<long>{});
    zero.add(0, 0, LONG_MIN);
    zero.chmin(0, 0, LONG_MIN);
    zero.chmax(0, 0, LONG_MAX);
    check(zero, {});
    SegTreeBeats t({LONG_MIN, LONG_MAX, LONG_MIN, 0, LONG_MAX});
    t.chmax(0, 5, LONG_MAX);
    assert(t.prod(0, 5) == Wide(5) * LONG_MAX);
    t.chmin(0, 5, LONG_MIN);
    assert(t.all_prod() == Wide(5) * LONG_MIN);
    // 途中の遅延加算が long を超え、伝播中の子も一時的に long を超える。
    for (int i = 0; i < 30; ++i) {
        t.add(0, 5, LONG_MAX);
        t.chmin(0, 5, LONG_MIN);
    }
    check(t, std::vector<long>(5, LONG_MIN));
    t.chmax(0, 5, LONG_MAX);
    for (int i = 0; i < 30; ++i) {
        t.add(0, 5, LONG_MIN);
        t.chmax(0, 5, LONG_MAX);
    }
    check(t, std::vector<long>(5, LONG_MAX));
    t.chmin(0, 5, 1);
    t.add(1, 4, 3);
    t.chmax(2, 5, 5);
    t.dump();
    check(t, {1, 4, 5, 5, 5});

    for (int n = 1, ways = 3; n <= 6; ++n, ways *= 3) {
        for (int mask = 0; mask < ways; ++mask) {
            std::vector<long> a(n);
            int code = mask;
            for (auto& v : a) {
                v = code % 3 - 1;
                code /= 3;
            }
            for (int l = 0; l < n; ++l)
                for (int r = l + 1; r <= n; ++r) {
                    SegTreeBeats s(a);
                    auto b = a;
                    s.chmin(l, r, 0);
                    for (int i = l; i < r; ++i) b[i] = std::min(b[i], 0L);
                    s.add(0, n, -1);
                    for (long& x : b) --x;
                    s.chmax(l, r, -1);
                    for (int i = l; i < r; ++i) b[i] = std::max(b[i], -1L);
                    check(s, b);
                }
        }
    }
    std::mt19937 rng(5416);
    for (int trial = 0; trial < 500; ++trial) {
        int n = 1 + int(rng() % 64);
        std::vector<long> a(n);
        for (long& x : a) x = int(rng() % 201) - 100;
        SegTreeBeats s(a);
        for (int i = 0; i < 400; ++i) {
            int l = int(rng() % (n + 1)), r = int(rng() % (n + 1));
            if (l > r) std::swap(l, r);
            long x = int(rng() % 201) - 100;
            int op = int(rng() % 4);
            if (op == 0) s.add(l, r, x);
            if (op == 1) s.chmin(l, r, x);
            if (op == 2) s.chmax(l, r, x);
            Wide sum = 0;
            for (int j = l; j < r; ++j) {
                if (op == 0) a[j] += x;
                if (op == 1) a[j] = std::min(a[j], x);
                if (op == 2) a[j] = std::max(a[j], x);
                sum += a[j];
            }
            if (op == 3) assert(s.prod(l, r) == sum);
        }
        check(s, a);
    }
    constexpr int n = 200000;
    SegTreeBeats big(std::vector<long>(n, 0));
    for (int i = 0; i < n; ++i) big.add(i, n, 1);
    big.chmin(0, n, n / 2);
    big.chmax(0, n, n / 4);
    for (int i = 0; i < n; ++i) assert(big.get(i) == std::clamp(i + 1, n / 4, n / 2));
}
