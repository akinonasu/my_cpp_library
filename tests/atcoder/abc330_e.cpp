#include "data_structure/interval_set.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    // 長さ n の列の mex は n 以下。重複があっても、最後の 1 個が消えるまで集合に残す。
    std::vector<int> a(n), count(n + 1);
    IntervalSet<int> present;
    for (int& x : a) {
        std::cin >> x;
        if (x <= n && ++count[x] == 1) present.insert(x);
    }
    while (q--) {
        int i, x;
        std::cin >> i >> x;
        --i;
        int old = a[i];
        if (old <= n && --count[old] == 0) present.erase(old);
        a[i] = x;
        if (x <= n && ++count[x] == 1) present.insert(x);
        std::cout << present.mex() << '\n';
    }
}
