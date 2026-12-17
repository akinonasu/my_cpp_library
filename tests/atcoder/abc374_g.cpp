#include "graph/bfs.hpp"
#include "graph/dag_path_cover.hpp"
#include "graph/scc.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> s(n);
    for (auto& name : s) std::cin >> name;

    // 1 文字重ねてつなげられる商品名を辺で結ぶ。強連結成分内は 1 本の歩道ですべて回れる。
    StronglyConnectedComponents scc(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (s[i][1] == s[j][0]) scc.add_edge(i, j);
        }
    }
    auto dag = scc.build_dag();
    int k = scc.size();

    // 複数の文字列が途中の成分を共有してもよい。直接の辺だけでなく、到達可能な別の成分すべてを結ぶ。
    std::vector<std::vector<int>> closure(k);
    for (int i = 0; i < k; ++i) {
        auto dist = bfs(dag, i);
        for (int j = 0; j < k; ++j) {
            if (dist[j] > 0) closure[i].push_back(j);
        }
    }
    std::cout << dag_path_cover(closure).second.size() << '\n';
}
