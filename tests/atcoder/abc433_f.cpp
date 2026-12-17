#include "math/combination.hpp"
#include "math/modint.hpp"

#include <array>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    Combination<mint> comb(s.size());
    std::array<int, 10> left{}, right{};
    for (char c : s) ++right[c - '0'];

    mint ans = 0;
    for (char c : s) {
        int d = c - '0';
        --right[d];
        if (d < 9) {
            // 前半の最後をここに固定。左から d を k-1 個、右から d+1 を k 個選ぶ。
            // ヴァンデルモンドの畳み込みで Σ C(p,k-1) C(q,k) = C(p+q,p+1)。
            int p = left[d], q = right[d + 1];
            ans += comb.C(p + q, p + 1);
        }
        ++left[d];
    }
    std::cout << ans << '\n';
}
