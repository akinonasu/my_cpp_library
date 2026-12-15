#include "data_structure/segtree/sortable_segtree.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q, x;
    std::cin >> n >> q >> x;

    // 左から X を含むまでの長さを持つ。X がなければ区間全体の長さ。
    struct Prefix {
        int len;
        bool found;
    };
    auto op = [](Prefix a, Prefix b) {
        if (a.found) return a;
        return Prefix{a.len + b.len, b.found};
    };
    auto e = [] { return Prefix{0, false}; };

    // 順列なので各値をそのまま一意なソートキーにできる。
    std::vector<std::pair<int, Prefix>> a(n);
    for (auto& [key, prefix] : a) {
        std::cin >> key;
        prefix = {1, key == x};
    }
    SortableSegTree<Prefix, op, e> seg(a);
    while (q--) {
        int c, l, r;
        std::cin >> c >> l >> r;
        seg.sort(l - 1, r, c == 2);
    }
    std::cout << seg.all_prod().len << '\n';
}
