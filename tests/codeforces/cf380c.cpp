#include "data_structure/segtree/applied_segtree.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    using Bracket = applied_seg::BracketSequence;
    std::vector<Bracket::S> leaves;
    leaves.reserve(s.size());
    for (char c : s) leaves.push_back(Bracket::make(c));
    RangeBracket seg(leaves);

    int q;
    std::cin >> q;
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        // matched は成立するペアの数。区間から残せる括弧はこの 2 倍。
        std::cout << 2 * seg.prod(l - 1, r).matched << '\n';
    }
}
