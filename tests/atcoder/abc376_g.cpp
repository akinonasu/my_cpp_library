#include "graph/tree_minimum_inversions.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        std::vector<int> parent(n + 1, -1);
        std::vector<long> a(n + 1), d(n + 1, 1);
        for (int i = 1; i <= n; ++i) std::cin >> parent[i];
        for (int i = 1; i <= n; ++i) std::cin >> a[i];

        // 探索済みの根を先頭に置くと、i 回目に探索する頂点の前には根を含めて i 頂点ある。
        // 全頂点の d を 1 にすれば、その頂点の寄与は i × a[v]。期待値の分子を最小化できる。
        long cost = tree_minimum_inversions(parent, a, d).first;
        std::cout << mint(cost) / std::accumulate(a.begin(), a.end(), 0L) << '\n';
    }
}
