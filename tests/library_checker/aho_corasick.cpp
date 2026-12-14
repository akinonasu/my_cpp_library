#include "string/aho_corasick.hpp"
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<std::string> s(n);
    for (auto& t : s) std::cin >> t;
    AhoCorasick<> ac(s);

    // 登録した文字列をたどり直し、接頭辞の初出順に問題の頂点番号を振る。
    std::vector<int> id(ac.state_count(), -1), terminal(n);
    std::vector<std::pair<int, int>> info(ac.state_count());
    id[0] = 0;
    int size = 1;
    for (int i = 0; i < n; ++i) {
        int v = 0, link = 0;
        for (char c : s[i]) {
            int u = ac.next(v, c);
            // 親の最長真接尾辞から遷移する。長さ 1 の接頭辞のリンク先は根。
            link = v == 0 ? 0 : ac.next(link, c);
            if (id[u] == -1) {
                id[u] = size++;
                info[id[u]] = {id[v], link};
            }
            v = u;
        }
        terminal[i] = id[v];
    }

    std::cout << size << '\n';
    for (int i = 1; i < size; ++i) {
        auto [parent, link] = info[i];
        std::cout << parent << ' ' << id[link] << '\n';
    }
    for (int i = 0; i < n; ++i) std::cout << terminal[i] << (i + 1 == n ? '\n' : ' ');
}
