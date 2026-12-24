#include "graph/two_sat.hpp"
#include "math/prime.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <utility>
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

    // 各素数について、その素数を含む面を選ぶ条件が同時に真になるのは高々 1 個。
    TwoSat sat(n);
    std::vector<std::pair<int, bool>> group;
    for (int l = 0, k = int(choices.size()); l < k;) {
        int r = l;
        group.clear();
        while (r < k && choices[r].prime == choices[l].prime) {
            group.emplace_back(choices[r].card, choices[r].back);
            ++r;
        }
        sat.add_at_most_one(group);
        l = r;
    }
    std::cout << (sat.satisfiable() ? "Yes" : "No") << '\n';
}
