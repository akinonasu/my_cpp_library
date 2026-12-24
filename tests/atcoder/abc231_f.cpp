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
    // 同じ物を選べるので、両方の等号や点 i 自身も含めて数える。
    RectangleSum<long> gifts;
    for (int i = 0; i < n; ++i) {
        gifts.add_point(a[i], b[i]);
        gifts.add_query_le_ge(a[i], b[i]);
    }
    auto counts = gifts.solve();
    std::cout << std::accumulate(counts.begin(), counts.end(), 0L) << '\n';
}
