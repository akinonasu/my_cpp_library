#include "algorithm/weighted_absolute_sums.hpp"
#include "graph/tree_diameter.hpp"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

std::vector<long> read_eccentricities() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u, --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    return tree_eccentricities(g);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    auto a = read_eccentricities();
    auto b = read_eccentricities();
    long d = std::max(*std::max_element(a.begin(), a.end()), *std::max_element(b.begin(), b.end()));

    // 偏心度 a[i], b[j] の頂点を結んだときの直径は max(d, a[i] + b[j] + 1)。
    // 2*max(x,y) = x+y+|x-y| より、絶対値和の部分をまとめて計算する。
    std::vector<long> freq(d + 2);
    for (long x : b) ++freq[x + 1];
    auto cost = weighted_absolute_sums(freq);
    long sum_b = std::accumulate(b.begin(), b.end(), 0L);

    long twice_ans = 0;
    for (long x : a) {
        twice_ans += long(b.size()) * (d + x + 1) + sum_b + cost[d - x];
    }
    std::cout << twice_ans / 2 << '\n';
}
