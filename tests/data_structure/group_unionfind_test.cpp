#include "data_structure/unionfind/group_unionfind.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <sstream>
#include <vector>

using Perm = std::array<int, 3>;
Perm id() { return {0, 1, 2}; }
Perm mul(Perm p, Perm q) { return {p[q[0]], p[q[1]], p[q[2]]}; }
Perm inv(Perm p) {
    Perm q;
    for (int i = 0; i < 3; ++i) q[p[i]] = i;
    return q;
}
using UF = GroupUnionFind<Perm, mul, id, inv>;

int main() {
    assert(UF().count() == 0);
    UF uf(4);
    Perm p{1, 0, 2}, q{0, 2, 1};
    assert(mul(p, q) != mul(q, p));
    assert(!uf.merge(0, 0, p));
    assert(uf.merge(1, 2, q));
    assert(uf.merge(0, 1, p)); // 大きい成分が右なので、併合方向が反転する。
    assert(uf.merge(0, 2, mul(p, q)));
    assert(!uf.merge(0, 2, mul(q, p)));
    assert(uf.diff(0, 2) == mul(p, q));
    assert(uf.diff(2, 0) == mul(q, p));
    assert(uf.size(0) == 3 && uf.count() == 2 && !uf.same(1, 3));

    std::ostringstream dump;
    auto buf = std::cerr.rdbuf(dump.rdbuf());
    uf.dump();
    std::cerr.rdbuf(buf);
#ifdef LOCAL
    assert(dump.str() == "[0 1 2]\n[3]\n");
#else
    assert(dump.str().empty());
#endif

    // 4 頂点に 3 要素の置換を割り当てる全 6^4 通りから、受理済みの制約を満たすものだけを残す。
    std::vector<Perm> perms;
    Perm x = id();
    do {
        perms.push_back(x);
    } while (std::next_permutation(x.begin(), x.end()));
    using State = std::array<Perm, 4>;
    std::vector<State> all;
    for (auto a : perms)
        for (auto b : perms)
            for (auto c : perms)
                for (auto d : perms)
                    all.push_back({a, b, c, d});

    std::mt19937 rng(3811);
    for (int rep = 0; rep < 100; ++rep) {
        UF t(4);
        auto states = all;
        for (int i = 0; i < 30; ++i) {
            int u = rng() % 4, v = rng() % 4;
            auto w = perms[rng() % 6];
            auto next = states;
            std::erase_if(next, [&](const State& a) { return mul(a[u], w) != a[v]; });
            assert(t.merge(u, v, w) == !next.empty());
            if (!next.empty()) states.swap(next);
            for (int a = 0; a < 4; ++a) {
                int size = 0;
                for (int b = 0; b < 4; ++b) {
                    Perm d = mul(inv(states[0][a]), states[0][b]);
                    bool known = std::all_of(states.begin(), states.end(), [&](const State& s) { return mul(s[a], d) == s[b]; });
                    assert(t.same(a, b) == known);
                    if (known) assert(t.diff(a, b) == d);
                    size += known;
                }
                assert(t.size(a) == size && t.weight(a) == t.diff(t.leader(a), a));
            }
        }
    }

    // 平衡な併合で深い経路を作り、圧縮の前後で積の順序が保たれることを確認する。
    constexpr int n = 1 << 12;
    UF tree(n);
    std::vector<Perm> a(n);
    for (auto& v : a) v = perms[rng() % 6];
    for (int w = 1; w < n; w *= 2)
        for (int i = 0; i < n; i += 2 * w)
            assert(tree.merge(i, i + w, mul(inv(a[i]), a[i + w])));
    for (int i = n - 1; i >= 0; --i)
        assert(mul(a[0], tree.diff(0, i)) == a[i]);
    assert(tree.count() == 1);
}
