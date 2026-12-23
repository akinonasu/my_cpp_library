#include "algorithm/lis.hpp"
#include "geometry/chebyshev_manhattan_dist.hpp"

#include <algorithm>
#include <functional>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<long, long>> apples(n);
    for (auto& p : apples) {
        long t, x;
        std::cin >> t >> x;
        // 速さ 1 で次に間に合う条件は、t+x と t-x がともに減らないこと。
        p = manhattan_to_chebyshev(t, x);
    }
    std::sort(apples.begin(), apples.end());  // t+x が同じなら t-x の昇順。
    std::vector<long> v;
    v.reserve(n);
    for (auto [u, w] : apples) v.push_back(w);
    // 1 台が拾うのは非減少部分列。分割に必要な台数は最長狭義減少部分列の長さ。
    std::cout << lis_length(v, true, std::greater<>{}) << '\n';
}
