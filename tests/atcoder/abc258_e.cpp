#include "algorithm/two_pointers.hpp"
#include "graph/functional_graph.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    long x;
    std::cin >> n >> q >> x;
    std::vector<long> w(n);
    for (long& v : w) std::cin >> v;

    // 何周しても開始位置は同じ。端数が 0 なら、しゃくとりの最短区間は空になる。
    long total = std::accumulate(w.begin(), w.end(), 0L);
    long base = x / total * n, need = x % total, sum = 0;
    std::vector<long> count(n);
    FunctionalGraph boxes(n);
    shakutori_min(2 * n,
        [&] { return sum >= need; },
        [&](int r) { sum += w[r % n]; },
        [&](int l) { sum -= w[l % n]; },
        [&](int l, int r) {
            count[l] = base + (r - l);
            boxes.add_edge(l, r % n);  // 1 箱を詰めた後の、次の開始位置。
            return l + 1 < n;         // 各開始位置を 1 度ずつ処理したら終了。
        });
    boxes.build();

    while (q--) {
        long k;
        std::cin >> k;
        std::cout << count[boxes.jump(0, k - 1)] << '\n';
    }
}
