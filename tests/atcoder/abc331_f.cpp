#include "data_structure/segtree/segtree.hpp"
#include "string/rolling_hash.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::string s;
    std::cin >> n >> q >> s;

    struct Node {
        long forward, backward;
        int len;
    };
    // hash は長さ n までの連結に使う。更新後も元の文字列の区間を読む必要はない。
    static const RollingHash hash(s);
    auto op = [](Node a, Node b) {
        // ab を反転すると、反転した b の後ろに反転した a が続く。
        return Node{hash.concat(a.forward, b.forward, b.len), hash.concat(b.backward, a.backward, a.len), a.len + b.len};
    };
    auto e = [] { return Node{0, 0, 0}; };

    const RollingHash alphabet("abcdefghijklmnopqrstuvwxyz");
    auto leaf = [&](char c) {
        int i = c - 'a';
        long h = alphabet.get(i, i + 1);
        return Node{h, h, 1};
    };
    std::vector<Node> init(n);
    for (int i = 0; i < n; ++i) init[i] = leaf(s[i]);
    SegTree<Node, op, e> tree(init);

    // 更新・判定は O(log n)。基数は実行ごとに選び、衝突すると非回文を回文と誤判定し得る。
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int x;
            char c;
            std::cin >> x >> c;
            tree.set(x - 1, leaf(c));
        } else {
            int l, r;
            std::cin >> l >> r;
            auto part = tree.prod(l - 1, r);
            std::cout << (part.forward == part.backward ? "Yes" : "No") << '\n';
        }
    }
}
