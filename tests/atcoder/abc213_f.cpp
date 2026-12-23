#include "graph/cartesian_tree.hpp"
#include "string/suffix_array.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::string s;
    std::cin >> n >> s;

    auto sa = suffix_array(s);
    auto lcp = lcp_array(s, sa);
    auto tree = cartesian_tree(lcp);
    std::vector<long> ans(n);
    struct Frame {
        int node, l, r;  // 接尾辞の辞書順順位 [l, r)
        long sum;
    };
    std::vector<Frame> stack{{tree.root, 0, n, 0}};
    while (!stack.empty()) {
        auto [p, l, r, sum] = stack.back();
        stack.pop_back();
        if (p == -1) {
            ans[sa[l]] = sum + (n - sa[l]);  // 自分自身との LCP
            continue;
        }
        // 境界 p をまたぐ二つの接尾辞の LCP は、区間最小値 lcp[p] に等しい。
        int m = p + 1;
        long h = lcp[p];
        stack.push_back({tree.right[p], m, r, sum + h * (m - l)});
        stack.push_back({tree.left[p], l, m, sum + h * (r - m)});
    }
    for (long x : ans) std::cout << x << '\n';
}
