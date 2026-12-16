#include "graph/static_top_tree.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <string>
#include <vector>

using Graph = std::vector<std::vector<int>>;

// 行きがけ順の文字列。兄弟間と上下方向の両方で合成順序が答えに影響する。
struct Preorder {
    using Point = std::string;
    struct Path {
        std::string prefix, suffix;
    };

    static Point e() { return {}; }
    static Point rake(Point l, Point r) { return l + r; }
    static Path vertex(char x, Point l, Point r, bool leaf) {
        if (leaf) assert(l.empty() && r.empty());
        return {x + l, r};
    }
    static Path compress(const Path& f, const Path& g) { return {f.prefix + g.prefix, g.suffix + f.suffix}; }
    static Point finish(const Path& f) { return f.prefix + f.suffix; }
};

std::string naive(const Graph& g, const std::vector<char>& a, std::vector<std::string>& ans, int v, int p) {
    ans[v] = a[v];
    for (int u : g[v]) {
        if (u != p) ans[v] += naive(g, a, ans, u, v);
    }
    return ans[v];
}

// 大きい木では集約の回数も調べ、1 点の更新が線形になっていないことを確認する。
struct Sum {
    using Point = long;
    using Path = long;
    static inline int calls = 0;

    static Point e() { return 0; }
    static Point rake(Point l, Point r) {
        ++calls;
        return l + r;
    }
    static Path vertex(long x, Point l, Point r, bool) {
        ++calls;
        return x + l + r;
    }
    static Path compress(Path f, Path g) {
        ++calls;
        return f + g;
    }
    static Point finish(Path f) { return f; }
};

int main() {
    StaticTopTree<char, Preorder> one({{}}, {'x'});
    assert(one.all_prod() == "x");
    one.set(0, 'y');
    assert(one.get(0) == 'y' && one.subtree_prod(0) == "y");
    one.dump();

    std::mt19937 rng(351);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + int(rng() % 45), root = int(rng() % n);
        Graph g(n);
        for (int i = 1; i < n; ++i) {
            int p = int(rng() % i);
            g[p].push_back(i);
            g[i].push_back(p);
        }
        for (auto& adj : g) std::shuffle(adj.begin(), adj.end(), rng);
        std::vector<char> a(n);
        for (char& x : a) x = char('a' + rng() % 26);
        StaticTopTree<char, Preorder> tree(g, a, root);
        std::vector<std::string> ans(n);
        for (int q = 0; q <= 25; ++q) {
            if (q) {
                int v = int(rng() % n);
                a[v] = char('A' + rng() % 26);
                tree.set(v, a[v]);
                assert(tree.get(v) == a[v]);
            }
            naive(g, a, ans, root, -1);
            assert(tree.all_prod() == ans[root]);
            for (int v = 0; v < n; ++v) assert(tree.subtree_prod(v) == ans[v]);
        }
    }

    constexpr int n = 200000;
    for (bool chain : {false, true}) {
        Graph g(n);
        for (int v = 1; v < n; ++v) {
            int p = chain ? v - 1 : 0;
            g[p].push_back(v);
            g[v].push_back(p);
        }
        Sum::calls = 0;
        StaticTopTree<long, Sum> tree(g, std::vector<long>(n, 1));
        assert(tree.all_prod() == n && Sum::calls < 2 * n);
        Sum::calls = 0;
        tree.set(n - 1, 11);
        assert(Sum::calls < 50 && tree.all_prod() == n + 10);
        assert(tree.subtree_prod(n / 2) == (chain ? n / 2 + 10 : 1));
        assert(tree.subtree_prod(n - 1) == 11);
    }
}
