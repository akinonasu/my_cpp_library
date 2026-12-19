#include "string/palindromic_tree.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    int n = int(s.size());
    PalindromicTree<> tree(s);
    int root = tree.distinct_count();
    std::vector<std::vector<int>> children(root + 1);
    for (int id = 0; id < root; ++id) {
        int parent = tree.suffix_link(id);
        children[parent == -1 ? root : parent].push_back(id);
    }

    auto freq = tree.occurrences();
    std::vector<int> degree_at_length(n + 1);
    std::vector<long> ans(n + 2);
    auto dfs = [&](auto&& self, int id) -> void {
        int len = tree.length(id);
        // 回文の半分が回文なら、左右の半分は同じ。右半分は接尾辞リンクをたどる祖先にある。
        int degree = degree_at_length[len / 2] + 1;
        degree_at_length[len] = degree;
        ans[degree] += freq[id];
        for (int child : children[id]) self(self, child);
        degree_at_length[len] = 0;
    };
    for (int id : children[root]) dfs(dfs, id);

    for (int k = n; k >= 1; --k) ans[k] += ans[k + 1];
    for (int k = 1; k <= n; ++k) std::cout << ans[k] << (k == n ? '\n' : ' ');
}
