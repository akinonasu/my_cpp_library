#include "algorithm/plane_sweap.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n), b(n);
    for (int& x : a) std::cin >> x;
    for (int& x : b) std::cin >> x;

    // 高橋君に i を渡すとき、青木君に渡せる j は A_j <= A_i かつ B_j >= B_i。
    // 同じ物を選べるので、長方形の境界や点 i 自身も含めて数える。
    RectangleSum<long> gifts;
    for (int i = 0; i < n; ++i) {
        gifts.add_point(a[i], b[i]);
        gifts.add_query(0, a[i] + 1, b[i], 1'000'000'001);
    }
    auto counts = gifts.solve();
    std::cout << std::accumulate(counts.begin(), counts.end(), 0L) << '\n';
}
