#include "algorithm/interval_tiling.hpp"
#include "string/z_algorithm.hpp"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s, t;
    std::cin >> s >> t;
    auto z = z_algorithm(s + '#' + t);
    int n = int(t.size()), offset = int(s.size()) + 1;
    std::vector<std::pair<long, long>> intervals;
    for (int i = 0; i < n; ++i) {
        intervals.emplace_back(i, i + z[offset + i]);
    }

    // 区間が重なっても、手前の接頭辞を次の開始位置で切れば連結できる。
    std::cout << min_interval_cover_count(0, n, intervals) << '\n';
}
