#include "math/sparse_matrix_det.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <random>
#include <utility>
#include <vector>

// Wiedemann 法。判定不能な場合だけ新しい乱数でやり直し、確定した値のみ出力する。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, k;
    std::cin >> n >> k;
    std::vector<std::vector<std::pair<int, mint>>> a(n);
    while (k--) {
        int i, j, x;
        std::cin >> i >> j >> x;
        a[i].emplace_back(j, x);
    }
    std::mt19937_64 rng(std::random_device{}());
    while (true) {
        auto [ok, det] = try_sparse_matrix_det(a, rng);
        if (ok) {
            std::cout << det << '\n';
            return 0;
        }
    }
}
