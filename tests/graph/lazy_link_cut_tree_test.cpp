#include "graph/lazy_link_cut_tree.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <sstream>
#include <vector>

// 順序も検査するため、和に加えて先頭から 1, 2, ... を掛けた重み付き和を持つ。
constexpr long mod = 51061;
struct Path {
    long sum, weighted;
    int len;
    bool operator==(const Path&) const = default;
};
std::ostream& operator<<(std::ostream& os, Path x) { return os << x.sum; }
Path vertex(long x) { return {x, x, 1}; }
Path leaf() { return vertex(0); }
Path e() { return {}; }
Path op(Path x, Path y) {
    return {(x.sum + y.sum) % mod, (x.weighted + y.weighted + x.len * y.sum) % mod, x.len + y.len};
}

struct Affine {
    long a, b;
};
Affine id() { return {1, 0}; }
Affine composition(Affine f, Affine g) {
    return {f.a * g.a % mod, (f.a * g.b + f.b) % mod};
}
Path mapping(Affine f, Path x) {
    return {(f.a * x.sum + f.b * x.len) % mod, (f.a * x.weighted + f.b * x.len * (x.len + 1) / 2) % mod, x.len};
}
using Tree = LazyLinkCutTree<Path, op, e, Affine, mapping, composition, id, leaf>;

void check_basic() {
    Tree initial({{2}, {}, {3, 0}, {2}}, {vertex(1), vertex(2), vertex(3), vertex(4)});
    assert(!initial.same(0, 1));
    initial.apply(0, 3, {1, 2});
    assert((initial.prod(3, 0) == Path{14, 25, 3}));
    assert(initial.cut(0, 2) && initial.link(1, 3));
    assert((initial.prod(1, 2) == Path{13, 29, 3}));

    Tree empty(0), single(1);
    assert(!single.link(0, 0) && !single.cut(0, 0));
    single.apply(0, 0, {0, 8});
    assert(single.get(0) == vertex(8));
    Tree t({vertex(1), vertex(2), vertex(3), vertex(4)});
    assert(t.link(0, 1) && t.link(1, 2) && t.link(1, 3));
    assert(!t.link(0, 2) && !t.cut(0, 2));
    t.apply(0, 2, {2, 1});
    t.apply(2, 0, {3, 4});
    std::ostringstream out;
    auto* saved = std::cerr.rdbuf(out.rdbuf());
    empty.dump();
    t.dump();
    std::cerr.rdbuf(saved);
#ifdef LOCAL
    assert(out.str() == "[]\n[13 19 25 4]\n");
#else
    assert(out.str().empty());
#endif
    assert((t.prod(0, 2) == Path{57, 126, 3}));
    assert((t.prod(2, 0) == Path{57, 102, 3}));
    t.apply(3, 0, {0, 5});
    t.set(1, vertex(9));
    assert(t.cut(1, 0) && !t.same(3, 0) && !t.cut(0, 1));
    assert(t.link(0, 2));
    assert((t.prod(3, 0) == Path{44, 118, 4}));
}

using Graph = std::vector<std::vector<int>>;

// 隣接リストからパスを復元し、更新も積も各頂点を直接たどって比較する。
std::vector<int> path(const Graph& graph, int u, int v) {
    std::vector<int> parent(graph.size(), -1), q{v};
    parent[v] = v;
    for (int i = 0; i < int(q.size()); ++i)
        for (int y : graph[q[i]]) {
            if (parent[y] != -1) continue;
            parent[y] = q[i];
            q.push_back(y);
        }
    if (parent[u] == -1) return {};
    std::vector<int> p;
    for (int x = u; x != v; x = parent[x]) p.push_back(x);
    p.push_back(v);
    return p;
}

void check_random() {
    std::mt19937 rng(67321);
    for (int n = 1; n <= 40; ++n) {
        Tree t(n);
        Graph graph(n);
        std::vector<long> a(n);
        for (int i = 0; i < 4000; ++i) {
            int u = rng() % n, v = rng() % n, type = rng() % 12;
            auto p = path(graph, u, v);
            if (type == 0) {
                assert(t.same(u, v) == !p.empty());
            } else if (type == 1) {
                assert(t.get(u) == vertex(a[u]));
            } else if (type == 2) {
                a[u] = rng() % mod;
                t.set(u, vertex(a[u]));
            } else if (type == 3 || type == 4) {
                if (type == 3 && p.size() >= 2) v = p[1];
                bool edge = std::find(graph[u].begin(), graph[u].end(), v) != graph[u].end();
                assert(t.cut(u, v) == edge);
                std::erase(graph[u], v);
                std::erase(graph[v], u);
            } else if (p.empty() || type == 5) {
                assert(t.link(u, v) == p.empty());
                if (p.empty()) {
                    graph[u].push_back(v);
                    graph[v].push_back(u);
                }
            } else if (type <= 9) {
                Affine f{long(rng() % mod), long(rng() % mod)};
                if (type == 6) f.a = 0;
                if (type == 7) f.a = 1;
                if (type == 8) f.b = 0;
                t.apply(u, v, f);
                for (int x : p) a[x] = (f.a * a[x] + f.b) % mod;
            } else {
                for (int d = 0; d < 2; ++d) {
                    long sum = 0, weighted = 0;
                    for (int j = 0; j < int(p.size()); ++j) {
                        sum += a[p[j]];
                        weighted += (j + 1) * a[p[j]];
                    }
                    assert((t.prod(p.front(), p.back()) == Path{sum % mod, weighted % mod, int(p.size())}));
                    std::reverse(p.begin(), p.end());
                }
            }
        }
        for (int u = 0; u < n; ++u) assert(t.get(u) == vertex(a[u]));
    }
}

void check_chain() {
    constexpr int n = 200000;
    Tree t(n);
    for (int i = 1; i < n; ++i) assert(t.link(i - 1, i));
    t.apply(0, n - 1, {1, 1});
    t.apply(n - 1, 0, {3, 4});
    assert(t.cut(n / 2, n / 2 - 1));
    assert(!t.same(0, n - 1) && t.link(0, n - 1));
    assert((t.prod(n / 2 - 1, n / 2) == Path{7L * n % mod, 7L * n * (n + 1) / 2 % mod, n}));
}

int main() {
    check_basic();
    check_random();
    check_chain();
}
