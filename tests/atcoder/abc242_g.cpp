#include "algorithm/mo.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n;
    std::vector<int> color(n);
    for (int& c : color) std::cin >> c;
    std::cin >> q;
    std::vector<std::pair<int, int>> queries(q);
    for (auto& [l, r] : queries) {
        std::cin >> l >> r;
        --l;
    }

    // 追加後にその色の人数が偶数なら 1 組増え、削除前に偶数なら 1 組減る。
    std::vector<int> count(n + 1), answer(q);
    int pairs = 0;
    auto add = [&](int i) {
        if (++count[color[i]] % 2 == 0) ++pairs;
    };
    auto remove = [&](int i) {
        if (count[color[i]]-- % 2 == 0) --pairs;
    };
    mo(n, queries, add, remove, [&](int id) { answer[id] = pairs; });
    for (int x : answer) std::cout << x << '\n';
}
