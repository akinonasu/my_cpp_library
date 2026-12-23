#include "algorithm/coordinate_compress.hpp"
#include "algorithm/inversion_num.hpp"

#include <cstdlib>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<long> s(n), t(n);
    for (auto& x : s) std::cin >> x;
    for (auto& x : t) std::cin >> x;
    auto from = coordinate_compress(s).first;
    auto to = coordinate_compress(t).first;

    // 人と空きマスを並べた列の隣接交換。空きマス同士は左から順に対応させる。
    // 人 i の左の空きマスは「座標 - 左の人数」個。その差だけ空きマスとすれ違う。
    std::vector<int> perm(n);
    long gaps = 0;
    for (int i = 0; i < n; ++i) {
        gaps += std::abs((s[i] - from[i]) - (t[i] - to[i]));
        perm[from[i]] = to[i];
    }
    // 人同士のすれ違いは、出発順に見た到着順位の転倒数。
    std::cout << gaps + inversion_number(perm) << '\n';
}
