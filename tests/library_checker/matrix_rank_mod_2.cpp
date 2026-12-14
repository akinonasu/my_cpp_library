#include "math/solve_gf2.hpp"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

// GF(2) 上で Ax = 0 の係数行列の階数を求める。
// 転置しても階数は変わらないので、縦長のときは行ごとのメモリ確保を減らす。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    if (n == 0 || m == 0) {
        std::cout << 0 << '\n';
        return 0;
    }
    std::vector<std::string> a;
    if (n <= m) {
        a.resize(n);
        for (auto& row : a) std::cin >> row;
    } else {
        a.assign(m, std::string(n, '0'));
        std::string row;
        for (int i = 0; i < n; ++i) {
            std::cin >> row;
            for (int j = 0; j < m; ++j) a[j][i] = row[j];
        }
        std::swap(n, m);
    }
    std::cout << solve_gf2(m, a, std::vector<int>(n)).rank << '\n';
}
