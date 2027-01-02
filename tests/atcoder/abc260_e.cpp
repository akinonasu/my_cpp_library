#include "algorithm/prefix_sums.hpp"
#include "algorithm/two_pointers.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> at(m);
    for (int i = 0; i < n; ++i) {
        int a, b;
        std::cin >> a >> b;
        at[a - 1].push_back(i);
        at[b - 1].push_back(i);
    }
    std::vector<int> seen(n), diff(m + 2);
    int covered = 0;
    shakutori_min(
        m,
        [&] { return covered == n; },
        [&](int r) {
            for (int id : at[r]) if (seen[id]++ == 0) ++covered;
        },
        [&](int l) {
            for (int id : at[l]) if (--seen[id] == 0) --covered;
        },
        [&](int l, int r) {
            if (r < 0) return false;
            // 左端 l の有効な長さは r-l 以上 m-l 以下の連続した範囲。
            ++diff[r - l];
            --diff[m - l + 1];
            return true;
        });
    auto p = prefix_sums(diff);
    for (int k = 1; k <= m; ++k) {
        if (k > 1) std::cout << ' ';
        std::cout << p[k + 1];
    }
    std::cout << '\n';
}
