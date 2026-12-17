#include "data_structure/fenwick_tree.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    FenwickTree<int> seen(n);
    mint open = 0, ans = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        --x;
        // 順列なので x より小さい値は左右合わせて x 個。
        int left = seen.sum(x), right = x - left;
        seen.add(x, 1);

        // 山と谷は交互。上りで始まり下りで終わればよい。
        // open は上りで始まった部分列の数。x を末尾から 2 番目に固定して数える。
        ans += (open + left) * right;
        open = 2 * open + left;
    }
    std::cout << ans.val() << '\n';
}
