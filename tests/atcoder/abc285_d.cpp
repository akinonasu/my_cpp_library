#include "graph/topological_sort.hpp"

#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::map<std::string, int> owner;
    std::vector<std::string> target(n);
    for (int i = 0; i < n; ++i) {
        std::string s;
        std::cin >> s >> target[i];
        owner[s] = i;
    }

    // 希望名の現在の持ち主が先に変更する必要がある。希望名は相異なるので、この順序だけ守ればよい。
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n; ++i) {
        auto it = owner.find(target[i]);
        if (it != owner.end()) g[it->second].push_back(i);
    }
    std::cout << (topological_sort(g).first ? "Yes" : "No") << '\n';
}
