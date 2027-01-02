#include "algorithm/previous_greater_indices.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    auto prev_max = previous_greater_indices(a);
    auto neg = a;
    for (int& x : neg) x = -x;
    auto prev_min = previous_greater_indices(neg);
    std::vector<mint> hi(n + 1), lo(n + 1), pref(n + 2);
    pref[1] = 1; // 空の分割の積は1。
    for (int i = 0; i < n; ++i) {
        int p = prev_max[i] + 1, q = prev_min[i] + 1;
        // 最後の区間の最大・最小が変わらない開始位置と、a[i] になる開始位置を分ける。
        hi[i + 1] = hi[p] + mint(a[i]) * (pref[i + 1] - pref[p]);
        lo[i + 1] = lo[q] + mint(a[i]) * (pref[i + 1] - pref[q]);
        pref[i + 2] = pref[i + 1] + hi[i + 1] - lo[i + 1];
    }
    std::cout << (hi[n] - lo[n]).val() << '\n';
}
