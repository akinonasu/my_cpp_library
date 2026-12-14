#include "data_structure/segtree/applied_segtree.hpp"
#include "data_structure/segtree/lazy_segtree.hpp"

#include <bit>
#include <iostream>
#include <vector>

using F = applied_seg::Affine<int>;
struct Node {
    F::S f;
    int len;
};

// 左の区間の後に右の区間を適用する。
Node op(Node l, Node r) { return {F::op(l.f, r.f), l.len + r.len}; }
Node e() { return {F::e(), 0}; }

// 代入ごとに 2^k 回の合成を並べ、先頭の添字を遅延タグにする。
// 更新区間に完全に含まれる節点の長さは必ず 2 の冪なので、反映は O(1)。
std::vector<F::S> powers;
int id() { return -1; }
int composition(int f, int g) { return f == id() ? g : f; }
Node mapping(int f, Node s) {
    if (f == id() || s.len == 0) return s;
    return {powers[f + std::countr_zero(unsigned(s.len))], s.len};
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<Node> a(n);
    for (auto& [f, len] : a) {
        std::cin >> f.a >> f.b;
        len = 1;
    }
    LazySegTree<Node, op, e, int, mapping, composition, id> seg(a);
    powers.reserve(q * std::bit_width(unsigned(n)));
    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        if (t == 0) {
            F::S f;
            std::cin >> f.a >> f.b;
            int start = int(powers.size());
            for (int len = 1; len <= r - l; len *= 2) {
                powers.push_back(f);
                f = F::op(f, f);
            }
            seg.apply(l, r, start);
        } else {
            int x;
            std::cin >> x;
            std::cout << seg.prod(l, r).f.eval(x) << '\n';
        }
    }
}
