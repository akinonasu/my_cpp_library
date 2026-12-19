#include "algorithm/digit_dp.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <string>
#include <vector>

// Codeforces 628D: https://codeforces.com/problemset/problem/628/D
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int m, d;
    std::string a, b;
    if (!(std::cin >> m >> d >> a >> b)) return 0;
    const int n = int(a.size());
    auto allowed = [d](int index, int digit) {
        return (digit == d) == (index % 2 == 1);
    };

    using Mint = mint1000000007;
    std::vector<Mint> empty(m), init(m);
    init[0] = 1;
    // 同じ桁数の範囲なので、右端からの桁位置を左からの添字に直せる。
    auto trans = [&](const std::vector<Mint>& cur, std::vector<Mint>& next, int digit, int place) {
        if (!allowed(n - 1 - place, digit)) return;
        for (int r = 0; r < m; ++r) next[(10 * r + digit) % m] += cur[r];
    };
    auto counts = digit_dp_fold(a, b, init, empty, trans);

    // fold の上端は含まれないため、b だけ別に判定する。
    int rem = 0;
    bool valid = true;
    for (int i = 0; i < n; ++i) {
        int digit = b[i] - '0';
        valid &= allowed(i, digit);
        rem = (10 * rem + digit) % m;
    }
    std::cout << counts[0] + (valid && rem == 0) << '\n';
}
