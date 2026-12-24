#include "graph/two_sat.hpp"
#include "math/prime.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::array<int, 2>> a(n);
    int max_a = 1;
    for (auto& [x, y] : a) {
        std::cin >> x >> y;
        max_a = std::max({max_a, x, y});
    }

    PrimeSieve sieve(max_a);
    struct Choice {
        int prime, card;
        bool back;
    };
    std::vector<Choice> choices;
    for (int i = 0; i < n; ++i) {
        for (int side = 0; side < 2; ++side) {
            for (auto [p, e] : sieve.factorize(a[i][side])) choices.push_back({p, i, side == 1});
        }
    }
    std::sort(choices.begin(), choices.end(), [](const Choice& x, const Choice& y) { return x.prime < y.prime; });

    int k = int(choices.size()), aux = 0;
    for (int j = 1; j < k; ++j) aux += choices[j - 1].prime == choices[j].prime;
    // 各素数について、その素数を含む面を選ぶ条件が同時に真になるのは高々 1 個。
    TwoSat sat(n + aux);
    int next_var = n, prev = -1;
    for (int j = 0; j < k; ++j) {
        auto [p, card, back] = choices[j];
        if (j == 0 || choices[j - 1].prime != p) prev = -1;
        // prev は同じ素数のこれまでの選択肢が 1 個でも真になった場合に真を強制する補助変数。
        if (prev != -1) sat.add_clause(prev, false, card, !back);
        if (j + 1 < k && choices[j + 1].prime == p) {
            int cur = next_var++;
            sat.add_clause(card, !back, cur, true);
            if (prev != -1) sat.add_clause(prev, false, cur, true);
            prev = cur;
        }
    }
    std::cout << (sat.satisfiable() ? "Yes" : "No") << '\n';
}
