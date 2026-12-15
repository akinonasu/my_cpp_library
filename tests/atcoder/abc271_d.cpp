#include "algorithm/subset_sum_bitset.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int n, s;
    std::cin >> n >> s;
    std::vector<int> diff(n);
    std::string side(n, 'H');
    for (int i = 0; i < n; ++i) {
        int a, b;
        std::cin >> a >> b;
        // まず全カードを小さい面にそろえる。反転すると表裏の差だけ総和が増える。
        if (a > b) side[i] = 'T';
        s -= std::min(a, b);
        diff[i] = std::abs(a - b);
    }
    if (s < 0) {
        std::cout << "No\n";
        return 0;
    }

    // 残りの和を作る添字だけ反転する。残りが 0 なら反転は不要。
    auto [ok, ids] = subset_sum_restore(diff, s);
    if (!ok) {
        std::cout << "No\n";
        return 0;
    }
    for (int i : ids) side[i] = side[i] == 'H' ? 'T' : 'H';
    std::cout << "Yes\n" << side << '\n';
}
