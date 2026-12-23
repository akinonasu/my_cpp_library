#include "graph/static_top_tree.hpp"
#include "math/modint.hpp"
#include "string/trie.hpp"

#include <iostream>
#include <string>
#include <vector>

struct Vertex {
    mint p = 0;
    bool has_both = false;
};

struct CoverDP {
    using Point = mint;
    struct Path {
        mint a, b;
    };

    static Point e() { return 1; }
    static Point rake(Point l, Point r) { return l * r; }

    // 接頭辞自身を選ぶ確率を p とすると、被覆確率は p + (1-p)*f_A*f_B。
    // 片方の子が存在しないなら定数 p。重い子の確率 t について一次式を作る。
    static Path vertex(Vertex x, Point l, Point r, bool) {
        return {x.has_both ? (1 - x.p) * l * r : mint(0), x.p};
    }
    static Path compress(Path f, Path g) { return {f.a * g.a, f.a * g.b + f.b}; }
    static Point finish(Path f) { return f.b; }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    Trie<2, 'A'> trie;
    for (int i = 0; i < n; ++i) {
        std::string s;
        std::cin >> s;
        trie.insert(s, i);
    }

    // 最初に全単語の Trie を固定木にする。単語の追加は終端の確率変更だけ。
    int m = trie.node_count();
    std::vector<std::vector<int>> g(m);
    std::vector<Vertex> a(m);
    std::vector<int> ends(n);
    for (int v = 0; v < m; ++v) {
        const auto& node = trie.nodes[v];
        if (node.word_id != -1) ends[node.word_id] = v;
        a[v].has_both = node.next[0] != -1 && node.next[1] != -1;
        for (int u : node.next) {
            if (u == -1) continue;
            g[v].push_back(u);
            g[u].push_back(v);
        }
    }

    StaticTopTree<Vertex, CoverDP> tree(g, a);
    mint total = 1, half = mint(2).inv();
    for (int v : ends) {
        a[v].p = half;
        tree.set(v, a[v]);
        // 一様に選ぶ部分集合の被覆確率に、全ての部分集合の個数を掛ける。
        total *= 2;
        std::cout << total * tree.all_prod() << '\n';
    }
}
