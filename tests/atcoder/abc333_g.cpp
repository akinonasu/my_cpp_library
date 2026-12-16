#include "math/stern_brocot_tree.hpp"

#include <iostream>
#include <string>

int main() {
    std::string r;
    long n;
    std::cin >> r >> n;

    // 小数を整数の比のまま扱い、分母が n 以下の下限・上限を求める。
    long num = 0, den = 1;
    for (char c : r.substr(r.find('.') + 1)) {
        num = num * 10 + (c - '0');
        den *= 10;
    }
    auto diff = [&](long p, long q) { return __int128_t(p) * den - __int128_t(q) * num; };
    auto [lo, hi] = stern_brocot_search(n, diff, n);

    // 両候補の誤差を通分して比べる。同じ誤差なら値の小さい方を採る。
    auto left = -diff(lo.first, lo.second) * hi.second;
    auto right = diff(hi.first, hi.second) * lo.second;
    auto [p, q] = left <= right ? lo : hi;
    std::cout << p << ' ' << q << '\n';
}
