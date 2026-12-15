#include "data_structure/sparse_table.hpp"

#include <cstdlib>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n), b(n), da(n - 1), db(n - 1);
    for (int& x : a) std::cin >> x;
    for (int& x : b) std::cin >> x;

    // 縦の隣接差は列によらず、横の隣接差は行によらない。
    for (int i = 0; i + 1 < n; ++i) {
        da[i] = std::abs(a[i + 1] - a[i]);
        db[i] = std::abs(b[i + 1] - b[i]);
    }
    SparseGcd<int> rows(da), cols(db);
    while (q--) {
        int h1, h2, w1, w2;
        std::cin >> h1 >> h2 >> w1 >> w2;
        --h1;
        --w1;
        // 左上の値と縦横の差から全マスを復元できる。1 行・1 列なら対応する差の GCD は 0。
        int g = std::gcd(a[h1] + b[w1], rows.prod(h1, h2 - 1));
        std::cout << std::gcd(g, cols.prod(w1, w2 - 1)) << '\n';
    }
}
