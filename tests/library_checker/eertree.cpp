#include "string/palindromic_tree.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    PalindromicTree<> tree;
    std::vector<int> parent, suffix;
    for (char c : s) {
        int p = tree.longest_suffix();
        int id = tree.push_back(c);
        suffix.push_back(id + 1);
        if (id < int(parent.size())) continue;

        // 新しい回文の両端を除くと、追加直前の回文接尾辞になる。
        // 接尾辞リンクをたどる回数は、最長回文接尾辞の伸びが 1 文字あたり高々 2 なので合計 O(|s|)。
        int len = tree.length(id) - 2;
        if (len <= 0) {
            parent.push_back(len); // 奇数根は -1、偶数根は 0。
        } else {
            while (tree.length(p) > len) p = tree.suffix_link(p);
            parent.push_back(p + 1);
        }
    }
    std::cout << tree.distinct_count() << '\n';
    for (int i = 0; i < tree.distinct_count(); ++i) {
        std::cout << parent[i] << ' ' << tree.suffix_link(i) + 1 << '\n';
    }
    for (int i = 0; i < int(suffix.size()); ++i) {
        if (i) std::cout << ' ';
        std::cout << suffix[i];
    }
    std::cout << '\n';
}
