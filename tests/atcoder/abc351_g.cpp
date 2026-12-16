#include "graph/static_top_tree.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

struct HashDP {
    using Point = mint;
    struct Path {
        mint a, b;
    };

    static Point e() { return 1; }
    static Point rake(Point l, Point r) { return l * r; }

    // 重い子の答えを t とすると、この頂点の答えは (軽い子の積) * t + x。
    // 葉は定数 x とし、0 を含む積でも割り算なしで更新できる。
    static Path vertex(mint x, Point l, Point r, bool leaf) { return {leaf ? mint(0) : l * r, x}; }
    static Path compress(Path f, Path g) { return {f.a * g.a, f.a * g.b + f.b}; }
    static Point finish(Path f) { return f.b; }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<std::vector<int>> g(n);
    for (int v = 1; v < n; ++v) {
        int p;
        std::cin >> p;
        --p;
        g[p].push_back(v);
        g[v].push_back(p);
    }
    std::vector<mint> a(n);
    for (auto& x : a) std::cin >> x;
    StaticTopTree<mint, HashDP> tree(g, a);
    while (q--) {
        int v, x;
        std::cin >> v >> x;
        tree.set(v - 1, x);
        std::cout << tree.all_prod() << '\n';
    }
}
