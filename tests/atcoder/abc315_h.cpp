#include "math/convolution/relaxed_convolution.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr int mod = 998244353;
    int n;
    std::cin >> n;
    RelaxedConvolution conv;
    int f = 1, sum = 0;
    for (int i = 1; i <= n; ++i) {
        int a;
        std::cin >> a;
        // F_{i-1} を追加すると j+k=i-1 の分が返る。累積すれば j+k<i の総和になる。
        sum = (sum + conv.push(f, f)) % mod;
        f = int(long(a) * sum % mod);
        if (i > 1) std::cout << ' ';
        std::cout << f;
    }
    std::cout << '\n';
}
