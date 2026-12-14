#include "math/kth_root_integer.hpp"
#include "math/quotient_ranges.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    long n;
    std::cin >> n;
    // 商は 1 から s までと、分母が n/(s+1) 以下のときの s を超える商に分かれる。
    long s = kth_root_integer(n);
    std::cout << s + n / (s + 1) << '\n';
    // 各区間の右端 r-1 は n/商 に等しいため、異なる商を昇順に出力できる。
    for_each_quotient(n, [&](long, long r, long) {
        std::cout << r - 1 << (r == n + 1 ? '\n' : ' ');
    });
}
