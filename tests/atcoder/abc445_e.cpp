#include "data_structure/distinct_top_k.hpp"
#include "math/modint.hpp"
#include "math/prime.hpp"

#include <iostream>
#include <map>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    PrimeSieve sieve(10'000'000);  // 全テストケースで共有する。
    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        std::map<int, monoid::DistinctTopK<2, int>> by_prime;
        for (int i = 0; i < n; ++i) {
            int a;
            std::cin >> a;
            for (auto [p, e] : sieve.factorize(a)) by_prime[p].add(i, e);
        }

        mint lcm = 1;
        std::vector<mint> loss(n, 1);
        for (const auto& [p, top] : by_prime) {
            auto [i, first] = top[0];
            int second = top.size() == 2 ? top[1].second : 0;
            lcm *= mint(p).pow(first);
            // 最大の添字 i を除いたときだけ指数が第 2 位まで下がる。同率なら差は 0。
            loss[i] *= mint(p).pow(first - second);
        }
        for (int i = 0; i < n; ++i) {
            if (i) std::cout << ' ';
            std::cout << lcm / loss[i];
        }
        std::cout << '\n';
    }
}
