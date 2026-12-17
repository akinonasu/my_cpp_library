#include "graph/maximum_weight_antichain.hpp"

#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::string> s(n);
    for (auto& text : s) std::cin >> text;

    // 同じ文字列は同時に選べず、他との包含関係も同じなので最大の重みだけ残す。
    std::map<std::string, long> best;
    for (const auto& text : s) {
        long a;
        std::cin >> a;
        auto& w = best[text];
        w = std::max(w, a);
    }
    s.clear();
    std::vector<long> weight;
    for (const auto& [text, w] : best) {
        s.push_back(text);
        weight.push_back(w);
    }

    // 真の部分文字列からそれを含む文字列へ。長さが増えるので DAG となり、選べる集合はちょうど反鎖。
    n = int(s.size());
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (s[i].size() < s[j].size() && s[j].contains(s[i])) g[i].push_back(j);
        }
    }
    std::cout << maximum_weight_antichain(g, weight).first << '\n';
}
