#include "algorithm/inversion_num.hpp"
#include "algorithm/prefix_sums.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::string s;
    std::cin >> n >> s;

    // 先頭 i 文字の「B の個数 − A の個数」を差分として持つ。
    // 区間 [l, r) で A の方が多い ⇔ diff[l] > diff[r] なので、転倒数が答え。
    auto diff = prefix_sums<int>(n, [&](int i) { return (s[i] == 'B') - (s[i] == 'A'); });
    std::cout << inversion_number(diff) << '\n';
}
