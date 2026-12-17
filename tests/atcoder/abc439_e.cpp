#include "algorithm/lis.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<long, long>> kites(n);
    for (auto& [a, b] : kites) std::cin >> a >> b;

    // 糸が触れないためには A, B がともに狭義増加する必要がある。
    // 同じ A では B を降順にして、B の LIS がその中から高々 1 人だけ選ぶようにする。
    std::sort(kites.begin(), kites.end(), [](const auto& x, const auto& y) {
        if (x.first != y.first) return x.first < y.first;
        return x.second > y.second;
    });
    std::vector<long> b(n);
    for (int i = 0; i < n; ++i) b[i] = kites[i].second;
    std::cout << lis_length(b) << '\n';
}
