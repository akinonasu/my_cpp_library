#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <sstream>
#include <vector>
#include "data_structure/unionfind/persistent_unionfind.hpp"

int main() {
    PersistentUnionFind empty;
    assert(empty.count(0) == 0 && empty.versions() == 1);
    PersistentUnionFind uf(4);
    int a = uf.merge(0, 0, 1);
    int b = uf.merge(a, 1, 2);
    int c = uf.merge(a, 1, 0);
    int d = uf.merge(c, 2, 3);
    assert(a == 1 && b == 2 && c == 3 && d == 4);
    assert(uf.count(0) == 4 && uf.count(a) == 3 && uf.count(b) == 2 && uf.count(c) == 3);
    assert(uf.same(b, 0, 2) && !uf.same(d, 0, 2));
    assert(uf.size(b, 2) == 3 && uf.size(d, 2) == 2);
    std::ostringstream dump;
    auto buf = std::cerr.rdbuf(dump.rdbuf());
    uf.dump();
    std::cerr.rdbuf(buf);
#ifdef LOCAL
    assert(dump.str() == "[0 1]\n[2 3]\n");
#else
    assert(dump.str().empty());
#endif

    // 版ごとに成分ラベルの列を丸ごと保存して比較する。
    std::mt19937 rng(2388);
    for (int n = 1; n <= 32; ++n) {
        PersistentUnionFind t(n);
        std::vector<std::vector<int>> states(1, std::vector<int>(n));
        std::iota(states[0].begin(), states[0].end(), 0);
        for (int i = 1; i <= 250; ++i) {
            int v = rng() % 4 ? i - 1 : int(rng() % i);
            int x = rng() % n, y = rng() % n;
            auto s = states[v];
            int from = s[x], to = s[y];
            std::replace(s.begin(), s.end(), from, to);
            states.push_back(s);
            int w = t.merge(v, x, y);
            assert(w == i && t.versions() == i + 1);
        }
        for (int v = 0; v < t.versions(); ++v) {
            auto s = states[v];
            int count = 0;
            for (int x = 0; x < n; ++x) {
                int r = t.leader(v, x);
                assert(s[r] == s[x] && t.leader(v, r) == r);
                count += x == r;
                assert(t.size(v, x) == std::count(s.begin(), s.end(), s[x]));
                for (int y = 0; y < n; ++y)
                    assert(t.same(v, x, y) == (s[x] == s[y]));
            }
            assert(t.count(v) == count);
        }
    }

    PersistentUnionFind wide(INT_MAX);
    int v = wide.merge(0, INT_MAX - 1, 0);
    assert(wide.same(v, 0, INT_MAX - 1) && wide.count(v) == INT_MAX - 1);
    assert(!wide.same(0, 0, INT_MAX - 1));

    // 代表元までの経路が長い木。
    constexpr int n = 1 << 15;
    PersistentUnionFind large(n);
    int latest = 0;
    for (int w = 1; w < n; w *= 2)
        for (int l = 0; l < n; l += 2 * w)
            latest = large.merge(latest, l, l + w);
    assert(large.size(latest, n - 1) == n && large.count(latest) == 1);
    assert(large.size(latest - 1, n - 1) == n / 2);
}
