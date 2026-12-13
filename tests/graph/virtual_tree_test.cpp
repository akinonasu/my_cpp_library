#include "graph/tree/virtual_tree.hpp"
#include "graph/tree/parent_tree.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

// 全組の LCA を親配列から求め、必要な頂点とその最近の祖先を照合する。
void check(const std::vector<int>& par, const std::vector<int>& keys, const VirtualTree& vt) {
    int n = int(par.size()), k = int(vt.vertex.size());
    assert(int(vt.parent.size()) == k && int(vt.length.size()) == k && int(vt.marked.size()) == k);
    std::vector<char> marked(n), keep(n);
    for (int u : keys) marked[u] = keep[u] = 1;
    for (int u : keys) {
        std::vector<char> path(n);
        for (int x = u; x != -1; x = par[x]) path[x] = 1;
        for (int v : keys) {
            while (v != -1 && !path[v]) v = par[v];
            if (v != -1) keep[v] = 1;
        }
    }
    std::vector<int> index(n, -1);
    for (int i = 0; i < k; ++i) {
        int u = vt.vertex[i];
        assert(0 <= u && u < n && keep[u] && index[u] == -1 && vt.marked[i] == marked[u]);
        index[u] = i;
        int p = par[u], d = 1;
        while (p != -1 && !keep[p]) p = par[p], ++d;
        if (p != -1) assert(0 <= index[p] && index[p] < i);
        assert(vt.parent[i] == (p == -1 ? -1 : index[p]));
        assert(vt.length[i] == (p == -1 ? 0 : d));
    }
    for (int i = 0; i < n; ++i) assert(keep[i] == (index[i] != -1));
}

int main() {
    check({}, {}, virtual_tree(Graph{}, {}));
    check({}, {}, virtual_tree(Tree{}, {}));
    check({-1}, {0, 0}, virtual_tree(Graph(1), {0, 0}));
    std::mt19937 rng(27182);
    for (int trial = 0; trial < 2000; ++trial) {
        int n = 1 + int(rng() % 42), root = int(rng() % n);
        Graph g(n);
        std::vector<int> par(n, -1);
        bool forest = trial % 3 == 0;
        for (int i = 1; i < n; ++i) {
            if (forest && rng() % 4 == 0) continue;
            int v = (root + i) % n, u = (root + int(rng() % i)) % n;
            par[v] = u;
            g[v].push_back(u);
            g[u].push_back(v);
        }
        Tree tree(par);
        for (int rep = 0; rep < 4; ++rep) {
            std::vector<int> keys(rng() % (n + 5));
            for (int& u : keys) u = int(rng() % n);
            auto a = virtual_tree(tree, keys);
            check(par, keys, a);
            for (int i = 1; i < int(a.vertex.size()); ++i)
                assert(tree.tin(a.vertex[i - 1]) < tree.tin(a.vertex[i]));
            if (!forest) {
                check(par, keys, virtual_tree(g, keys, root));
                if (!root) check(par, keys, virtual_tree(g, keys));
            }
        }
    }

    constexpr int n = 200000;
    Graph chain(n);
    std::vector<int> par(n, -1);
    for (int i = 1; i < n; ++i) {
        par[i] = i - 1;
        chain[i].push_back(i - 1);
        chain[i - 1].push_back(i);
    }
    std::vector<int> keys{n - 1, 7, 0, 7};
    check(par, keys, virtual_tree(chain, keys));
    check(par, keys, virtual_tree(Tree(par), keys));
}
