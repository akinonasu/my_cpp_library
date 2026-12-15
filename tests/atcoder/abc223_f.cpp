#include "data_structure/segtree/applied_segtree.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::string s;
    std::cin >> n >> q >> s;
    using Bracket = applied_seg::BracketSequence;
    std::vector<Bracket::S> leaves(n);
    for (int i = 0; i < n; ++i) leaves[i] = Bracket::make(s[i]);
    RangeBracket seg(leaves);

    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        --l;  // 1 始まりの閉区間を [l, r) に変換する。交換する右端は r - 1。
        if (type == 1) {
            auto left = seg.get(l);
            seg.set(l, seg.get(r - 1));
            seg.set(r - 1, left);
        } else {
            // 区間内で対応しない開き括弧も閉じ括弧も残らなければ正しい。
            auto part = seg.prod(l, r);
            std::cout << (part.open == 0 && part.close == 0 ? "Yes" : "No") << '\n';
        }
    }
}
