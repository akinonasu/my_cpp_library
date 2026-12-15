#include "data_structure/fenwick_tree.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::string s;
    std::cin >> n >> q >> s;

    // 隣り合う 2 文字が同じ場所を 1 とする。区間反転で変わるのは両端をまたぐペアだけ。
    std::vector<int> same(n - 1);
    for (int i = 0; i + 1 < n; ++i) same[i] = s[i] == s[i + 1];
    FenwickTree<int> bad(same);
    auto flip = [&](int i) {
        same[i] ^= 1;
        bad.set(i, same[i]);
    };

    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        --l;
        if (type == 1) {
            if (l > 0) flip(l - 1);
            if (r < n) flip(r - 1);
        } else {
            // 文字列 [l, r) に含まれるペアの左端は [l, r - 1)。
            std::cout << (bad.sum(l, r - 1) == 0 ? "Yes" : "No") << '\n';
        }
    }
}
