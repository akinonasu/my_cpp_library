#include "algorithm/mo.hpp"
#include "math/choose2.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::vector<std::pair<int, int>> queries(q);
    for (auto& [l, r] : queries) {
        std::cin >> l >> r;
        --l;
    }

    // 出し入れする 1 個と組む 2 個を、追加前・削除後の同じ値の c 個から選ぶ。
    std::vector<int> count(200001);
    std::vector<long> answer(q);
    long triples = 0;
    auto add = [&](int i) {
        int c = count[a[i]]++;
        triples += choose2(c);
    };
    auto remove = [&](int i) {
        int c = --count[a[i]];
        triples -= choose2(c);
    };
    mo(n, queries, add, remove, [&](int id) { answer[id] = triples; });
    for (long x : answer) std::cout << x << '\n';
}
