#include "data_structure/fenwick_tree.hpp"
#include "math/prime.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    std::vector<std::pair<int, int>> queries(q);
    int max_b = 0;
    for (auto& [a, b] : queries) {
        std::cin >> a >> b;
        max_b = std::max(max_b, b);
    }

    // 1 回の削除で消える素数は高々 1 個。最初の q + max_b 個の素数があれば十分。
    int limit;
    for (int upper = 2;; upper *= 2) {
        PrimeSieve sieve(upper);
        limit = sieve.kth_prime(q + max_b - 1);
        if (limit != -1) break;
    }

    // 正整数 x の生存状態は添字 x - 1。残存数から b 番目を探す。
    std::vector<char> alive(limit, 1);
    FenwickTree<int> counts(std::vector<int>(limit, 1));
    for (auto [a, b] : queries) {
        // a が削除済みなら、その倍数もすべて削除済み。
        if (a <= limit && alive[a - 1]) {
            for (int x = a; x <= limit; x += a) {
                if (!alive[x - 1]) continue;
                alive[x - 1] = 0;
                counts.add(x - 1, -1);
            }
        }
        std::cout << counts.lower_bound(b) + 1 << '\n';
    }
}
