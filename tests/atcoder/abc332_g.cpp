#include "graph/rank_one_bipartite_flow.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<long> a(n), b(m), u(n), v(m);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;

    // 色 i のボールを箱 j に入れられる上限は i*j。色と箱の番号をそのまま係数にする。
    std::iota(u.begin(), u.end(), 1L);
    std::iota(v.begin(), v.end(), 1L);
    std::cout << long(rank_one_bipartite_flow(a, b, u, v)) << '\n';
}
