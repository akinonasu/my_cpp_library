#include "data_structure/segtree/arithmetic.hpp"
#include "graph/cartesian_tree.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

struct Subtree {
    int root, l, r;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<long> neg(n);
    for (long& x : neg) {
        std::cin >> x;
        x = -x;
    }
    // 符号を反転すると、部分木 [l, r) の根はその区間の一番左の最大値になる。
    auto tree = cartesian_tree(neg);
    RangeArithmetic<long> ans(n + 1);
    std::vector<Subtree> stack{{tree.root, 0, n}};
    while (!stack.empty()) {
        auto [i, l, r] = stack.back();
        stack.pop_back();
        if (tree.left[i] != -1) stack.push_back({tree.left[i], l, i});
        if (tree.right[i] != -1) stack.push_back({tree.right[i], i + 1, r});

        // i を含む区間は左端と右端の選び方がそれぞれ i-l+1 通りと r-i 通り。
        // 小さい方を x、大きい方を y とすると、長さ k ごとの個数は k → x → x+y-k。
        int x = std::min(i - l + 1, r - i);
        int y = std::max(i - l + 1, r - i);
        long value = -neg[i];
        ans.apply_arithmetic_add(1, x + 1, value, value);
        ans.apply_add(x + 1, y + 1, x * value);
        ans.apply_arithmetic_add(y + 1, x + y, (x - 1) * value, -value);
    }
    for (int k = 1; k <= n; ++k) std::cout << ans.prod_sum(k, k + 1) << '\n';
}
