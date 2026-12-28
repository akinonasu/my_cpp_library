#include "graph/link_cut_tree.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

long add(long x, long y) { return x + y; }
long zero() { return 0; }
std::string concat(const std::string& a, const std::string& b) { return a + b; }
std::string empty_string() { return {}; }

using Graph = std::vector<std::vector<int>>;

// 愚直に v から BFS し、u から親をたどる。
std::string path(const Graph& g, const std::vector<std::string>& a, int u, int v) {
    int n = int(a.size());
    std::vector<int> parent(n, -1), q{v};
    parent[v] = v;
    for (int i = 0; i < int(q.size()); ++i) {
        int x = q[i];
        for (int y = 0; y < n; ++y) {
            if (g[x][y] && parent[y] == -1) {
                parent[y] = x;
                q.push_back(y);
            }
        }
    }
    if (parent[u] == -1) return {};
    std::string ans;
    for (int x = u; x != v; x = parent[x]) ans += a[x];
    return ans + a[v];
}

int main() {
    using Tree = LinkCutTree<long, add, zero>;
    const Graph forest{{2}, {}, {3, 0}, {2}};
    LinkCutTree<std::string, concat, empty_string> initial(forest, {"a", "b", "c", "d"});
    assert(initial.prod(3, 0) == "dca" && !initial.same(0, 1));
    assert(initial.cut(0, 2) && initial.link(1, 3));
    assert(initial.prod(1, 2) == "bdc" && !initial.same(0, 3));

    Tree empty(0), t(4);
    assert(t.get(0) == 0 && t.prod(0, 0) == 0);
    assert(!t.link(0, 0) && !t.cut(0, 0));
    assert(t.link(0, 1) && t.link(1, 2) && t.link(1, 3));
    assert(!t.link(2, 0) && !t.cut(2, 0));
    t.set(1, 5000000000L);
    t.set(3, -1);
    assert(t.prod(3, 2) == 4999999999L && t.prod(1, 1) == t.get(1));
    assert(t.cut(1, 3) && !t.cut(3, 1) && !t.same(0, 3));
    std::ostringstream out;
    auto* saved = std::cerr.rdbuf(out.rdbuf());
    empty.dump();
    t.dump();
    std::cerr.rdbuf(saved);
#ifdef LOCAL
    assert(out.str() == "[]\n[0 5000000000 0 -1]\n");
#else
    assert(out.str().empty());
#endif

    std::mt19937 rng(76251);
    for (int n = 1; n <= 24; ++n) {
        Graph g(n, std::vector<int>(n));
        std::vector<std::string> a(n);
        for (int i = 0; i < n; ++i) a[i] = char('a' + i);
        LinkCutTree<std::string, concat, empty_string> tree(a);
        for (int step = 0; step < 4000; ++step) {
            int u = int(rng() % n), v = int(rng() % n);
            auto s = path(g, a, u, v);
            switch (rng() % 5) {
            case 0:
                assert(tree.link(u, v) == s.empty());
                if (s.empty()) g[u][v] = g[v][u] = 1;
                break;
            case 1:
                assert(tree.cut(u, v) == bool(g[u][v]));
                g[u][v] = g[v][u] = 0;
                break;
            case 2:
                a[u] = char('A' + rng() % 26);
                tree.set(u, a[u]);
                assert(tree.get(u) == a[u]);
                break;
            default:
                if (!s.empty()) {
                    assert(tree.prod(u, v) == s);
                    std::reverse(s.begin(), s.end());
                    assert(tree.prod(v, u) == s);
                }
                assert(tree.same(u, v) == !s.empty());
            }
        }
    }

    // 直線状の木で深い補助木を作り、辺をつなぎ替える。
    int n = 200000;
    Tree chain(std::vector<long>(n, 1000000000L));
    for (int i = 1; i < n; ++i) assert(chain.link(i - 1, i));
    assert(chain.prod(0, n - 1) == n * 1000000000L);
    for (int i = 1; i < n; ++i) {
        assert(chain.cut(i, i - 1));
        assert(!chain.same(i, i - 1));
        assert(chain.link(0, i));
        chain.set(i, i);
        assert(chain.prod(i, 0) == 1000000000L + i);
    }
    assert(chain.prod(n - 1, 1) == 1000000000L + n);
}
