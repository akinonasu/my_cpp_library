#include <iostream>
#include <tuple>
#include <vector>

#include "graph/classify_msf_edges.hpp"

// Codeforces 160D: https://codeforces.com/problemset/problem/160/D
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::tuple<int, int, long>> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long w;
        std::cin >> u >> v >> w;
        edges.emplace_back(u - 1, v - 1, w);
    }

    // 入力順の分類を、問題で指定されたラベルに直す。
    for (auto type : classify_msf_edges(n, edges)) {
        if (type == MsfEdge::All) std::cout << "any\n";
        else if (type == MsfEdge::Some) std::cout << "at least one\n";
        else std::cout << "none\n";
    }
}
