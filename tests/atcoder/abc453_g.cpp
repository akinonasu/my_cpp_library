#include "data_structure/segtree/persistent_segtree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, q;
    std::cin >> n >> m >> q;
    // 最初は全数列が全要素 0 の版を共有する。コピーは版番号の代入だけでよい。
    PersistentRangeSum<> seg(m);
    std::vector<int> version(n);
    while (q--) {
        int type, x;
        std::cin >> type >> x;
        --x;
        if (type == 1) {
            int y;
            std::cin >> y;
            version[x] = version[y - 1];
        } else if (type == 2) {
            int y;
            long z;
            std::cin >> y >> z;
            // 新しい版に移るのは x だけ。他の数列はコピー時点の値を保つ。
            version[x] = seg.set(version[x], y - 1, z);
        } else {
            int l, r;
            std::cin >> l >> r;
            std::cout << seg.prod(version[x], l - 1, r) << '\n';
        }
    }
}
