#include "graph/maximum_weight_antichain.hpp"
#include "string/palindromic_tree.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    PalindromicTree tree;
    std::vector<int> longest;
    for (char c : s) longest.push_back(tree.push_back(c));

    int n = tree.distinct_count();
    std::vector<std::vector<int>> g(n);
    for (int v = 0; v < n; ++v) {
        // 端に接する真の部分回文は、対称性により最長の真の回文接尾辞に含まれる。
        int suffix = tree.suffix_link(v);
        if (suffix != -1) g[v].push_back(suffix);

        // 端に接しないものは、両端を 1 文字ずつ除いた回文 [l+1,r-1) に含まれる。
        auto [l, r] = tree.first_occurrence(v);
        if (r - l > 2) {
            int inner = longest[r - 2];
            while (tree.length(inner) > r - l - 2) inner = tree.suffix_link(inner);
            g[v].push_back(inner);
        }
    }
    // この DAG の到達関係が包含関係。重み 1 の反鎖で最大個数になる。
    std::cout << maximum_weight_antichain(g, std::vector<long>(n, 1)).first << '\n';
}
